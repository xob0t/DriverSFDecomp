#ifndef DSF_CORE_STDIO_FILE_H
#define DSF_CORE_STDIO_FILE_H

#include "common/dsf_base.h"
#include <stdio.h>

class StdioFile {
    FILE *m_stream;

public:
    StdioFile();
    ~StdioFile();
    void Close();
};

DSF_LAYOUT_ASSERT(sizeof(StdioFile) == 4, stdio_file_size);

#endif
