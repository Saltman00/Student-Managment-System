#ifndef FILE_IO_H
#define FILE_IO_H

#include "structures.h"
#include "students.h"
#include "course.h"


void save_data_to_file(Node* root, const char* filename);


void load_data_from_file(Node** root, const char* filename);

#endif /* FILE_IO_H */
