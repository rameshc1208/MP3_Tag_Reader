#ifndef EDIT_H
#define EDIT_H
void edit_tag(const char *filename,const char *tag_flag,const char *tag_value);
void create_backup(const char *filename);

typedef enum
{
    e_failure,
    e_success,
    e_view,
    e_edit,
    e_help

} OperationType;

OperationType read_and_validate_args(int argc,char *argv[]);
void print_help();
void print_error();

#endif

