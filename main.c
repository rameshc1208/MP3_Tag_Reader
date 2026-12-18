#include <stdio.h>
#include <string.h>

#include "mp3.h"
#include "edit.h"

OperationType read_and_validate_args(int argc,char *argv[])
{
    if (argc == 1)
    {
        return e_failure;
    }

    if (strcmp(argv[1], "--help") == 0)
    {
        return e_help;
    }

    if (strcmp(argv[1], "-v") == 0)
    {
        if (argc < 3)
        {
            printf("Error: No mp3 file "
                   "provided for viewing\n");

            return e_failure;
        }

        return e_view;
    }

    if (strcmp(argv[1], "-e") == 0)
    {
        if (argc < 5)
        {
            printf("Error: Not enough argument "
                   "for edit operation\n");

            return e_failure;
        }
        if (
            strcmp(argv[2], "-t") == 0 ||
            strcmp(argv[2], "-a") == 0 ||
            strcmp(argv[2], "-A") == 0 ||
            strcmp(argv[2], "-m") == 0 ||
            strcmp(argv[2], "-y") == 0 ||
            strcmp(argv[2], "-c") == 0
           )
        {
            return e_edit;
        }

        printf("Error: Invalid edit option %s\n",
               argv[2]);

        return e_failure;
    }
    return e_failure;
}

void print_help()
{
    printf("\n-------------HELP MENU-----------------\n");
    printf("1. -v -to view mp3 file contents\n");
    printf("2. -e -to edit mp3 file contents\n");
    printf("Flags:\n");
    printf("2.1  -t  Title (TIT2)\n");
    printf("2.2  -a  Artist (TPE1)\n");
    printf("2.3  -A  Album (TALB)\n");
    printf("2.4  -y  Year (TYER)\n");
    printf("2.5  -g  Genre/Content (TCON)\n");
    printf("2.6  -c  Composer (TCOM/COMM)\n");
    printf("------------------------------------------\n");
}

void print_error()
{
    printf("\n-----------------ERROR MESSAGE-------------\n");
    printf("ERROR : ./a.out : Invalid Arguments\n");
    printf("USAGE:\n");
    printf("To view please pass like : "
           "./a.out -v <-mp3_filename->\n");
    printf("To edit please pass like : \n"
           "./a.out -e -t|-a|-A|-m|-y|-c "
           "changing -text mp3_filename\n");
    printf("To get help pass like : "
           "./a.out --help\n");
    printf("-----------------------------------------------\n");
}

int main(int argc, char *argv[])
{
    OperationType res = read_and_validate_args(argc, argv);

    switch (res)
    {
        case e_help:
            print_help();
            break;

        case e_view:
            printf("-----SELECTED VIEW DETAILS-------\n");
            view_mp3(argv[2]);
            break;

        case e_edit:
            printf("-----SELECTED EDIT OPERATION-----\n");
            edit_tag(argv[4],argv[2],argv[3]);
            printf("\n--------UPDATED MP3 DETAILS--------\n");
            view_mp3(argv[4]);
            break;

        case e_failure:

        default:
            print_error();
            break;
    }

    return 0;
}
