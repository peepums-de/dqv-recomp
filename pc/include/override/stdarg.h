// PC build: the compiler's variable arguments (MSL's stdarg.h is mwcc's)
#ifndef PC_STDARG_H
#define PC_STDARG_H
typedef __builtin_va_list va_list;
#define va_start(ap, parm) __builtin_va_start(ap, parm)
#define va_arg(ap, type)   __builtin_va_arg(ap, type)
#define va_end(ap)         __builtin_va_end(ap)
#define va_copy(d, s)      __builtin_va_copy(d, s)
#endif
