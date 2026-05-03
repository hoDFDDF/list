#ifndef _LIST_ERR_T_
#define _LIST_ERR_T_

typedef int ListErr_t;
 
enum {
    LIST_SUCCESS         = 0,
    LIST_PTR_NULL        = 1 << 0,
    LIST_DATA_NULL       = 1 << 1,
    LIST_ERROR_OVERFLOW  = 1 << 2,
    LIST_ERROR_UNDERFLOW = 1 << 3,
    LIST_ERROR_SIZE      = 1 << 4,
    LIST_INVALID_INDEX   = 1 << 5,
    LIST_NO_FREE_CELLS   = 1 << 6,
    LIST_VERIFIDE        = LIST_SUCCESS,
    DUMP_EXIT
};

#endif //_LIST_ERR_T_