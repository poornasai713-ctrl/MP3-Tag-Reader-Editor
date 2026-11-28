#include "mp3_tag_reader.h"
#include <stdio.h>
#include <string.h>
#include "colors.h"

//==================== OPEN MP3 FILE FOR VIEWING ====================//
Status open_mp3_file_view(TagOperationInfo *tagopinfo)
{
    if (!tagopinfo || !tagopinfo->filename || strlen(tagopinfo->filename) == 0)
    {
        fprintf(stderr, RED_BOLD "✗ Error: Missing MP3 file info.\n" RESET);
        return failure;
    }

    printf(YELLOW "→ Opening MP3 file: %s\n" RESET, tagopinfo->filename);

    tagopinfo->fptr_mp3 = fopen(tagopinfo->filename, "r");
    if (!tagopinfo->fptr_mp3)
    {
        fprintf(stderr, RED_BOLD "✗ Unable to open file '%s'. Check if it exists and is readable.\n" RESET, tagopinfo->filename);
        return failure;
    }

    printf(GREEN "✔ File opened successfully for viewing.\n" RESET);
    return success;
}

//==================== OPEN MP3 FILES FOR EDITING ====================//
Status open_mp3_file_edit(TagOperationInfo *tagopinfo)
{
    if (!tagopinfo || !tagopinfo->filename || strlen(tagopinfo->filename) == 0)
    {
        fprintf(stderr, RED_BOLD "✗ Error: Missing MP3 file info.\n" RESET);
        return failure;
    }

    printf(YELLOW "→ Opening MP3 files for editing...\n" RESET);

    tagopinfo->fptr_mp3 = fopen(tagopinfo->filename, "r+");
    if (!tagopinfo->fptr_mp3)
    {
        fprintf(stderr, RED_BOLD "✗ Cannot open original file '%s'.\n" RESET, tagopinfo->filename);
        return failure;
    }
    printf(BLUE_BOLD "✔ Original MP3 file opened: %s\n" RESET, tagopinfo->filename);

    tagopinfo->new_filename = "new.mp3";
    tagopinfo->fptr_new_mp3 = fopen(tagopinfo->new_filename, "w");
    if (!tagopinfo->fptr_new_mp3)
    {
        fprintf(stderr, RED_BOLD "✗ Cannot create new file '%s'.\n" RESET, tagopinfo->new_filename);
        fclose(tagopinfo->fptr_mp3);
        tagopinfo->fptr_mp3 = NULL;
        return failure;
    }
    printf(BLUE_BOLD "✔ New MP3 file created: %s\n" RESET, tagopinfo->new_filename);

    printf(GREEN "✔ Files ready for editing.\n" RESET);
    return success;
}

//==================== CLOSE FILES ====================//
void close_files(TagOperationInfo *tagopinfo)
{
    int closed_any = 0;

    if (tagopinfo->fptr_mp3)
    {
        fclose(tagopinfo->fptr_mp3);
        tagopinfo->fptr_mp3 = NULL;
        closed_any = 1;
        printf(GREEN "✔ Original MP3 file closed.\n" RESET);
    }

    if (tagopinfo->fptr_new_mp3)
    {
        fclose(tagopinfo->fptr_new_mp3);
        tagopinfo->fptr_new_mp3 = NULL;
        closed_any = 1;
        printf(GREEN "✔ New MP3 file closed.\n" RESET);
    }

    if (!closed_any)
        printf(YELLOW "→ No files were open.\n" RESET);
    else
        printf(GREEN_BOLD "✔ All files closed successfully.\n" RESET);
}

//==================== RENAME MP3 FILE AFTER EDIT ====================//
Status rename_mp3_file(TagOperationInfo *tagopinfo)
{
    if (remove(tagopinfo->filename) != 0)
    {
        perror(RED_BOLD "✗ Failed to remove original MP3 file" RESET);
        return failure;
    }
    printf(YELLOW "✔ Original file '%s' removed successfully.\n" RESET, tagopinfo->filename);

    if (rename(tagopinfo->new_filename, tagopinfo->filename) != 0)
    {
        perror(RED_BOLD "✗ Failed to rename new file" RESET);
        return failure;
    }
    printf(GREEN_BOLD "✔ New file renamed to '%s' successfully.\n" RESET, tagopinfo->filename);

    return success;
}
