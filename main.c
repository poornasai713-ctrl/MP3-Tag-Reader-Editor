
#include "colors.h"
#include "mp3_tag_reader.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// ======== FUNCTION DECLARATIONS ========
void print_usage();
void print_help();

// ======== MAIN FUNCTION ========
int main(int argc, char *argv[])
{
    TagOperationInfo tagInfo;
    tagInfo.fptr_mp3 = NULL;
    tagInfo.fptr_new_mp3 = NULL;

    // Check for minimum arguments
    if (argc < 2)
    {
        print_usage();
        return 0;
    }

    // Warn if too many arguments (user may have missed quotes)
    if (argc > 5)
    {
        printf(YELLOW "→ Warning: Tag content may contain spaces. Use quotes around it.\n" RESET);
        printf(CYAN "Example: ./a.out -e -t \"Song Title\" sample.mp3\n\n" RESET);
        return 0;
    }

    // Determine operation type
    tagInfo.op_type = check_operation_type(argv);

    // ------------------ HELP OPERATION ------------------
    if (tagInfo.op_type == OP_HELP)
    {
        if (argc == 2)
            print_help();
        else
            print_usage();
        return 0;
    }

    // ------------------ VIEW OPERATION ------------------
    if (tagInfo.op_type == OP_VIEW)
    {
        if (read_and_validate_view_args(argv, &tagInfo) == success)
        {
            if (view(&tagInfo) == success)
            {
                close_files(&tagInfo);
                printf(GREEN_BOLD "✔ SUCCESS: All tags displayed successfully.\n\n" RESET);
            }
            else
            {
                close_files(&tagInfo);
                printf(RED_BOLD "✗ ERROR: Unable to view tags.\n\n" RESET);
            }
        }
        else
        {
            printf(RED_BOLD "✗ Invalid arguments for view operation.\n" RESET);
            print_usage();
        }
    }

    // ------------------ EDIT OPERATION ------------------
    else if (tagInfo.op_type == OP_EDIT)
    {
        if (argc < 5)
        {
            print_usage();
            return 0;
        }

        if (read_and_validate_edit_args(argv, &tagInfo) == success)
        {
            if (edit(&tagInfo) == success)
            {
                close_files(&tagInfo);
                printf(GREEN_BOLD "✔ SUCCESS: Tag edited successfully.\n\n" RESET);
            }
            else
            {
                close_files(&tagInfo);
                printf(RED_BOLD "✗ ERROR: Failed to edit tag.\n\n" RESET);
            }
        }
        else
        {
            printf(RED_BOLD "✗ Invalid arguments for edit operation.\n" RESET);
            print_usage();
        }
    }

    // ------------------ UNKNOWN OPERATION ------------------
    else
    {
        printf(RED_BOLD "✗ Unknown operation. Use --help for guidance.\n" RESET);
        print_usage();
    }

    return 0;
}

// ======== DISPLAY USAGE INSTRUCTIONS ========
void print_usage()
{
    printf(MAGENTA_BOLD "\n┌────────────────────────── MP3 TAG READER ──────────────────────────┐\n" RESET);
    printf(CYAN "  Incorrect or missing arguments detected!\n\n" RESET);
    printf(GREEN "  How to use the program:\n" RESET);
    
    printf(YELLOW "    [View Tags]     " RESET " : ./a.out -v <mp3_file>\n");
    printf(YELLOW "    [Edit Tags]     " RESET " : ./a.out -e <option> \"new text\" <mp3_file>\n");
    printf(YELLOW "                     Options: -t Title | -a Artist | -A Album | -y Year | -m Comment | -c Genre\n");
    printf(YELLOW "    [Help]          " RESET " : ./a.out --help\n\n");
    
    printf(CYAN "  Example Commands:\n" RESET);
    printf(GREEN "    ./a.out -v Devara_Song.mp3\n");
    printf(GREEN "    ./a.out -e -t \"Devara Song (Remix)\" Devara_Song.mp3\n\n");
    
    printf(MAGENTA_BOLD "└────────────────────────────────────────────────────────────────────┘\n\n" RESET);
}


// ======== DISPLAY DETAILED HELP INSTRUCTIONS ========
void print_help()
{
    printf(MAGENTA_BOLD "\n┌──────────────────── MP3 TAG READER & EDITOR ─────────────────────┐\n" RESET);
    printf(CYAN "  Detailed Usage Instructions:\n\n" RESET);

    printf(GREEN "  Operations:\n" RESET);
    printf(YELLOW "    [View Tags] " RESET " : ./a.out -v <mp3_filename>\n");
    printf(YELLOW "    [Edit Tags] " RESET " : ./a.out -e <option> \"new text\" <mp3_filename>\n");
    printf(YELLOW "    [Help]      " RESET " : ./a.out --help\n\n");

    printf(CYAN "  Tag options for editing:\n" RESET);
    printf(YELLOW "    -t  -> Title\n" RESET);
    printf(YELLOW "    -a  -> Artist\n" RESET);
    printf(YELLOW "    -A  -> Album\n" RESET);
    printf(YELLOW "    -y  -> Year\n" RESET);
    printf(YELLOW "    -c  -> Comment\n" RESET);
    printf(YELLOW "    -m  -> Genre\n\n" RESET);

    printf(CYAN "  Example Commands:\n" RESET);
    printf(GREEN "    ./a.out -v Devara_Song.mp3\n");
    printf(GREEN "    ./a.out -e -t \"Devara Song (Remix)\" Devara_Song.mp3\n\n");

    printf(MAGENTA_BOLD "└──────────────────────────────────────────────────────────────────┘\n\n" RESET);
}
