/*
#if defined(TPMS_IMPL)
#ifdef _WIN32
#       if defined(DXFLIB_LIBRARY)
#           define DXFLIB_EXPORT __declspec(dllexport)
#       else
#           define DXFLIB_EXPORT __declspec(dllimport)
#       endif
#   else
#       define DXFLIB_EXPORT
#   endif
#else
#   define DXFLIB_EXPORT
#endif
*/

#ifdef TPMS_IMPL
   #define DXFLIB_EXPORT   __declspec(dllexport)
#else
   #define DXFLIB_EXPORT   __declspec(dllimport)
#endif
