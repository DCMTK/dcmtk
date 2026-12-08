/*
 *  Copyright (C) 2018-2026, OFFIS e.V.
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This software and supporting documentation were developed by
 *
 *    OFFIS e.V.
 *    R&D Division Health
 *    Escherweg 2
 *    D-26121 Oldenburg, Germany
 *
 *
 *  Module:  config
 *
 *  Author:  Jan Schlamelcher
 *
 *  Purpose: Test whether an STDLIBC iconv defines a default encoding.
 */

#include <iconv.h>

int main()
{
    int result = 1;
    iconv_t cd1 = iconv_open( "ASCII", "" );
    iconv_t cd2 = iconv_open( "", "ASCII" );
    if (((iconv_t)-1 != cd1) && ((iconv_t)-1 != cd2))
        result = 0;
    if ((iconv_t)-1 != cd1)
        iconv_close( cd1 );
    if ((iconv_t)-1 != cd2)
        iconv_close( cd2 );
    return result;
}
