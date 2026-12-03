#include "utils.h"

#define PATH_SEPERATOR "\\"

static int get_curr_working_dir(char *dst, size_t dst_size)
{
    #ifdef WIN
        int n;
        if ((n = GetCurrentDirectory(dst_size, dst)) == 0)
            return -1; //todo: better error handling
    #elif POSIX
        if ((getcwd(dst, dst_size)) == NULL)
            return -1; //todo: better error handling
    #else
        assert(0);
    #endif
    return 0;
}


/* public api */

int utils_build_path_relative(char *dst, char *src, size_t src_size)
{
    assert(src);

    char buf[1024];
    int res;
    if ((res = get_curr_working_dir(buf, 1024)))
        return -1;

    if ((res = snprintf(dst, 1024 + src_size, "%s%s%s", buf, PATH_SEPERATOR, src)))
        return -1;

    return 0;
}
