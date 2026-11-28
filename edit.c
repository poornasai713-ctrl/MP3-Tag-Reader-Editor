#include "mp3_tag_reader.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "colors.h"

Status read_and_validate_edit_args(char *argv[], TagOperationInfo *tagopinfo)
{
    printf(CYAN "Validating Arguments...\n" RESET);

    if (strcmp(argv[2], "-t") == 0)
        tagopinfo->tag_index = 0;
    else if (strcmp(argv[2], "-a") == 0)
        tagopinfo->tag_index = 1;
    else if (strcmp(argv[2], "-A") == 0)
        tagopinfo->tag_index = 2;
    else if (strcmp(argv[2], "-y") == 0)
        tagopinfo->tag_index = 3;
    else if (strcmp(argv[2], "-m") == 0)
        tagopinfo->tag_index = 4;
    else if (strcmp(argv[2], "-c") == 0)
        tagopinfo->tag_index = 5;
    else
    {
        fprintf(stderr, RED "Invalid tag option: '%s'\n" RESET, argv[2]);
        return failure;
    }

    // ✅ Check if new value is passed
    if (argv[3])
    {
        if (strlen(argv[3]) == 0)
        {
            fprintf(stderr, RED "Error: New value for tag cannot be empty\n" RESET);
            return failure;
        }

        switch (tagopinfo->tag_index)
        {
        case 0: case 1: case 2: case 4: case 5:
            strcpy(tagopinfo->new_value, argv[3]);
            break;

        case 3:
            if (strlen(argv[3]) != 4 || strspn(argv[3], "0123456789") != 4)
            {
                fprintf(stderr, RED "Error: Year must be a 4-digit number (ex-> 2025)\n" RESET);
                return failure;
            }
            strcpy(tagopinfo->new_value, argv[3]);
            break;

        default:
            fprintf(stderr, RED "Unknown tag type. Cannot apply change\n" RESET);
            return failure;
        }
    }
    else
    {
        fprintf(stderr, RED "Error: No new value provided for tag\n" RESET);
        return failure;
    }

    // Validate filename
    if (argv[4] == NULL)
    {
        fprintf(stderr, RED "Error: No MP3 file specified\n" RESET);
        return failure;
    }

    const char *filename = argv[4];
    int len = strlen(filename);
    if (len < 5 || strcmp(&filename[len - 4], ".mp3") != 0)
    {
        fprintf(stderr, RED "Error: Invalid file format. Provide a valid .mp3 file\n" RESET);
        return failure;
    }

    tagopinfo->filename = argv[4];
    printf(GREEN "MP3 File: %s\n" RESET, tagopinfo->filename);
    printf(GREEN "Arguments validated successfully\n\n" RESET);

    return success;
}


Status edit(TagOperationInfo *tagopinfo)
{
    printf(CYAN_BOLD "\n=== MP3 TAG MODIFICATION SEQUENCE STARTED ===\n" RESET);

    if (open_mp3_file_edit(tagopinfo) != success)
    {
        fprintf(stderr, RED_BOLD "✗ Unable to open MP3 file.\n" RESET);
        return failure;
    }

    if (check_id_and_version(tagopinfo) != success)
    {
        fprintf(stderr, RED_BOLD "✗ ID3 tag/version not detected.\n" RESET);
        return failure;
    }

    if (edit_mp3_tag(tagopinfo) != success)
    {
        fprintf(stderr, RED_BOLD "✗ Editing MP3 tags failed.\n" RESET);
        return failure;
    }

    if (rename_mp3_file(tagopinfo) != success)
    {
        fprintf(stderr, RED_BOLD "✗ File rename process failed.\n" RESET);
        return failure;
    }

    close_files(tagopinfo);
    strcpy(tagopinfo->filename, tagopinfo->filename);

    if (open_mp3_file_view(tagopinfo) != success)
    {
        fprintf(stderr, RED_BOLD "✗ Unable to reopen file for verification.\n" RESET);
        return failure;
    }

    if (view_mp3_tags(tagopinfo) != success)
    {
        fprintf(stderr, RED_BOLD "✗ Could not display updated tags.\n" RESET);
        return failure;
    }

    printf(GREEN_BOLD "✔ Tag modification completed successfully.\n\n" RESET);
    return success;
}

Status edit_mp3_tag(TagOperationInfo *tagopinfo)
{
    printf(BLUE_BOLD "→ Starting tag rewrite procedure...\n" RESET);

    if (copy_first_part(tagopinfo) != success)
    {
        fprintf(stderr, RED "✗ Failed to copy initial section.\n" RESET);
        return failure;
    }

    if (modify_tag(tagopinfo) != success)
    {
        fprintf(stderr, RED "✗ Failed to apply tag modification.\n" RESET);
        return failure;
    }

    if (copy_remaining(tagopinfo) != success)
    {
        fprintf(stderr, RED "✗ Error copying remaining content.\n" RESET);
        return failure;
    }

    printf(GREEN_BOLD "✔ Tag rewrite completed.\n" RESET);
    return success;
}

Status copy_first_part(TagOperationInfo *tagopinfo)
{
    printf(YELLOW_BOLD "→ Copying initial bytes from MP3...\n" RESET);
    rewind(tagopinfo->fptr_mp3);

    char ch;
    for (int i = 0; i < 10; i++)
    {
        if (fread(&ch, 1, 1, tagopinfo->fptr_mp3) != 1 ||
            fwrite(&ch, 1, 1, tagopinfo->fptr_new_mp3) != 1)
        {
            fprintf(stderr, RED "✗ Header read/write failure.\n" RESET);
            return failure;
        }
    }

    for (int i = 0; i < tagopinfo->tag_index; i++)
    {
        char tag[5] = {0};
        if (fread(tag, 4, 1, tagopinfo->fptr_mp3) != 1)
        {
            fprintf(stderr, RED "✗ Could not read tag identifier.\n" RESET);
            return failure;
        }

        unsigned char size_bytes[4];
        if (fread(size_bytes, 4, 1, tagopinfo->fptr_mp3) != 1)
        {
            fprintf(stderr, RED "✗ Could not read tag size.\n" RESET);
            return failure;
        }

        unsigned int size = convert_big_endian_to_little_endian(size_bytes);
        unsigned char flags[2];
        if (fread(flags, 2, 1, tagopinfo->fptr_mp3) != 1)
        {
            fprintf(stderr, RED "✗ Could not read tag flags.\n" RESET);
            return failure;
        }

        fwrite(tag, 4, 1, tagopinfo->fptr_new_mp3);
        fwrite(size_bytes, 4, 1, tagopinfo->fptr_new_mp3);
        fwrite(flags, 2, 1, tagopinfo->fptr_new_mp3);

        char *content = malloc(size);
        if (!content)
        {
            fprintf(stderr, RED "✗ Memory allocation failed.\n" RESET);
            return failure;
        }

        if (fread(content, size, 1, tagopinfo->fptr_mp3) != 1)
        {
            fprintf(stderr, RED "✗ Error reading tag content.\n" RESET);
            free(content);
            return failure;
        }

        fwrite(content, size, 1, tagopinfo->fptr_new_mp3);
        free(content);
    }

    printf(GREEN "✔ Initial part copied successfully.\n" RESET);
    return success;
}

void convert_int_to_big_endian(unsigned int value, unsigned char *bytes)
{
    bytes[0] = (value >> 24) & 0xFF;
    bytes[1] = (value >> 16) & 0xFF;
    bytes[2] = (value >> 8) & 0xFF;
    bytes[3] = value & 0xFF;
}

Status modify_tag(TagOperationInfo *tagopinfo)
{
    printf(CYAN_BOLD "→ Modifying target tag...\n" RESET);
    printf(BLUE "   New content: '%s'\n" RESET, tagopinfo->new_value);

    char tag[5] = {0};
    if (fread(tag, 4, 1, tagopinfo->fptr_mp3) != 1)
    {
        fprintf(stderr, RED "✗ Could not read tag.\n" RESET);
        return failure;
    }

    unsigned char size_bytes[4];
    if (fread(size_bytes, 4, 1, tagopinfo->fptr_mp3) != 1)
    {
        fprintf(stderr, RED "✗ Failed to get tag size.\n" RESET);
        return failure;
    }

    unsigned int original_size = convert_big_endian_to_little_endian(size_bytes);
    unsigned char flags[3];
    if (fread(flags, 3, 1, tagopinfo->fptr_mp3) != 1)
    {
        fprintf(stderr, RED "✗ Could not read tag flags.\n" RESET);
        return failure;
    }

    unsigned int new_size = strlen(tagopinfo->new_value);
    convert_int_to_big_endian(new_size + 1, size_bytes);

    fwrite(tag, 4, 1, tagopinfo->fptr_new_mp3);
    fwrite(size_bytes, 4, 1, tagopinfo->fptr_new_mp3);
    fwrite(flags, 3, 1, tagopinfo->fptr_new_mp3);
    fwrite(tagopinfo->new_value, new_size, 1, tagopinfo->fptr_new_mp3);

    printf(GREEN_BOLD "✔ Tag data updated successfully.\n" RESET);

    if (fseek(tagopinfo->fptr_mp3, original_size - 1, SEEK_CUR) != 0)
    {
        fprintf(stderr, RED "✗ Failed to skip old content.\n" RESET);
        return failure;
    }

    return success;
}

Status copy_remaining(TagOperationInfo *tagopinfo)
{
    printf(YELLOW_BOLD "→ Copying remaining file data...\n" RESET);

    char ch;
    while (fread(&ch, 1, 1, tagopinfo->fptr_mp3) == 1)
    {
        if (fwrite(&ch, 1, 1, tagopinfo->fptr_new_mp3) != 1)
        {
            fprintf(stderr, RED "✗ Write error.\n" RESET);
            return failure;
        }
    }

    if (ferror(tagopinfo->fptr_mp3))
    {
        fprintf(stderr, RED "✗ Read error on source file.\n" RESET);
        return failure;
    }

    printf(GREEN_BOLD "✔ Remaining data copied successfully.\n" RESET);
    return success;
}
