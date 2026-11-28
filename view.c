#include "mp3_tag_reader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "colors.h"

// Function to check operation type
OperationType check_operation_type(char *argv[])
{
    if (argv == NULL || argv[1] == NULL)
        return OP_INVALID;

    if (strcmp(argv[1], "-v") == 0)
        return OP_VIEW;
    else if (strcmp(argv[1], "-e") == 0)
        return OP_EDIT;
    else if (strcmp(argv[1], "--help") == 0)
        return OP_HELP;

    return OP_INVALID;
}

// Validate view arguments
Status read_and_validate_view_args(char *argv[], TagOperationInfo *tagopinfo)
{
    printf(CYAN_BOLD "\n>>> Validating view operation arguments...\n" RESET);

    if (argv[2] == NULL)
    {
        fprintf(stderr, RED_BOLD "✗ Error: No MP3 file specified.\n" RESET);
        return failure;
    }

    const char *filename = argv[2];
    int len = strlen(filename);

    if (len < 5 || strcmp(&filename[len - 4], ".mp3") != 0)
    {
        fprintf(stderr, RED_BOLD "✗ Error: Invalid file type. Provide a valid .mp3 file.\n" RESET);
        return failure;
    }

    tagopinfo->filename = argv[2];
    printf(GREEN_BOLD "✔ MP3 File: %s\n" RESET, tagopinfo->filename);
    printf(GREEN "✔ Arguments validated successfully.\n\n" RESET);

    return success;
}

// Main view function
Status view(TagOperationInfo *tagopinfo)
{
    printf(BLUE_BOLD "\n=== MP3 TAG VIEWER INITIATED ===\n" RESET);

    if (open_mp3_file_view(tagopinfo) != success)
    {
        fprintf(stderr, RED_BOLD "✗ Could not open MP3 file.\n" RESET);
        return failure;
    }
    printf(GREEN "✔ File opened successfully.\n" RESET);

    if (check_id_and_version(tagopinfo) != success)
    {
        fprintf(stderr, RED_BOLD "✗ ID3 tag/version not found.\n" RESET);
        return failure;
    }
    printf(GREEN "✔ ID3 tag version detected.\n" RESET);

    if (view_mp3_tags(tagopinfo) != success)
    {
        fprintf(stderr, RED_BOLD "✗ Failed to read MP3 tags.\n" RESET);
        return failure;
    }

    printf(GREEN_BOLD "\n✔ MP3 tag viewing completed.\n" RESET);
    return success;
}

// Check ID3 header and version
Status check_id_and_version(TagOperationInfo *tagopinfo)
{
    char header[5];
    rewind(tagopinfo->fptr_mp3);

    if (fread(header, sizeof(char), 5, tagopinfo->fptr_mp3) != 5)
    {
        fprintf(stderr, RED_BOLD "✗ Error: Unable to read ID3 header.\n" RESET);
        return failure;
    }

    if (strncmp(header, "ID3", 3) == 0)
    {
        printf(GREEN_BOLD "✔ ID3v2 tag found. Version: %d.%d\n" RESET, header[3], header[4]);
        return success;
    }

    printf(RED_BOLD "✗ No valid ID3 tag detected. Aborting.\n" RESET);
    return failure;
}

// Read and print MP3 tags
Status view_mp3_tags(TagOperationInfo *tagopinfo)
{
    printf(CYAN_BOLD "\n→ Reading MP3 Tags...\n" RESET);
    rewind(tagopinfo->fptr_mp3);
    fseek(tagopinfo->fptr_mp3, 10, SEEK_SET);

    const char *display_labels[6] = {"Title", "Artist", "Album", "Year", "Genre", "Comment"};
    const char *tag_ids[6] = {"TIT2", "TPE1", "TALB", "TYER", "TCON", "COMM"};
    char *tag_values[6] = {NULL};

    for (int i = 0; i < 6; i++)
        tag_values[i] = strdup("N/A");

    for (int i = 0; i < 6; i++)
    {
        char tag[5] = {0};
        if (fread(tag, 4, 1, tagopinfo->fptr_mp3) != 1)
            break;
        tag[4] = '\0';

        if (tag[0] < 'A' || tag[0] > 'Z')
            break;

        unsigned char size_bytes[4];
        if (fread(size_bytes, 4, 1, tagopinfo->fptr_mp3) != 1)
            break;

        unsigned int size = convert_big_endian_to_little_endian(size_bytes);
        fseek(tagopinfo->fptr_mp3, 3, SEEK_CUR); // skip flags

        char *content = (char *)malloc(size + 1);
        if (!content)
            return failure;

        fread(content, size - 1, 1, tagopinfo->fptr_mp3);
        content[size - 1] = '\0';

        for (int j = 0; j < 6; j++)
        {
            if (strcmp(tag, tag_ids[j]) == 0)
            {
                free(tag_values[j]);
                tag_values[j] = strdup(content);
                break;
            }
        }

        free(content);
    }

    // 🌈 Professional, color-coded MP3 Tag Box
    printf(MAGENTA_BOLD "\n╔════════════════════════════════════════════════════════════╗\n" RESET);
    printf(MAGENTA_BOLD   "║" RESET CYAN_BOLD "                    MP3 TAG INFORMATION                     " RESET MAGENTA_BOLD "║\n" RESET);
    printf(MAGENTA_BOLD   "╠══════════════╦═════════════════════════════════════════════╣\n" RESET);

    for (int i = 0; i < 6; i++)
    {
        printf(MAGENTA_BOLD "║ " RESET YELLOW_BOLD "%-12s" RESET MAGENTA_BOLD " │ " RESET CYAN_BOLD "%-43s" RESET MAGENTA_BOLD " ║\n" RESET,
               display_labels[i], tag_values[i]);
    }

    printf(MAGENTA_BOLD   "╚══════════════╩═════════════════════════════════════════════╝\n" RESET);

    for (int i = 0; i < 6; i++)
        free(tag_values[i]);

    return success;
}

// Convert big endian to little endian
unsigned int convert_big_endian_to_little_endian(unsigned char *bytes)
{
    return (bytes[0] << 21) | (bytes[1] << 14) | (bytes[2] << 7) | (bytes[3]);
}

// Dummy print
void print(const char *cont, int size)
{
    for (int i = 0; i < size; i++)
    {
        unsigned char ch = cont[i];
        if (ch >= 32 && ch <= 126)
            putchar(ch);
        else
            putchar('.');
    }
}
