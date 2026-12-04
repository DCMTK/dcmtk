/*
 *
 *  Copyright (C) 2014-2026, OFFIS e.V.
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
 *  Module:  ofstd
 *
 *  Author:  Jan Schlamelcher
 *
 *  Purpose: unit test for OFoptional
 *
 */

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#define OFTEST_OFSTD_ONLY
#include "dcmtk/ofstd/oftest.h"
#include "dcmtk/ofstd/ofoption.h"

struct test{test(int,bool){}bool doit(){return OFTrue;}};

STD_NAMESPACE istream& operator>>( STD_NAMESPACE istream& in, const test& ) { in.setstate(STD_NAMESPACE istream::failbit); return in; }

OFTEST(ofstd_optional)
{
#if defined(HAVE_DEFAULT_CONSTRUCTOR_DETECTION_VIA_SFINAE) || defined(_MSC_VER)
    OFCHECK( OFoptional_traits<int>::is_default_constructible::value );
    OFCHECK( !OFoptional_traits<test>::is_default_constructible::value );
#endif

    OFoptional<int> o0( 3 ), o1, o2( OFnullopt );

    OFCHECK( o0 && *o0 == 3 );

    OFCHECK( !o1 && !o2 );

    OFswap( o0, o1 );

    OFCHECK( !o0 && o1 && *o1 == 3 );

    o2 = 7;

    o1.swap( o2 );

    OFCHECK( o1 && o2 );
    OFCHECK( *o1 == 7 && *o2 == 3 );
    OFCHECK( o0 < o2 && o2 <= o1 );
    OFCHECK( o2.operator!=(o1) ); // this resolves operator ambiguity in C++20
    o1 = o2;
    OFCHECK( o1.operator==(o2) ); // this resolves operator ambiguity in C++20
    OFCHECK( o0 == OFnullopt );
    OFCHECK( OFnullopt == o0 );
    OFCHECK( o2 == 3 );
    OFCHECK( 3 == o2 );
    OFCHECK( o1 >= 1 );
    OFCHECK( 1 <= o1 );

    // compare const objects (with another object, a value and nullopt)
    const OFoptional<int> c0, c1( 1 ), c2( 2 ), c3( 3 );
    OFCHECK( c3 == o2 && o2 == c3 && c2 != c3 && c0 != c1 );
    OFCHECK( c0 < c1 && c1 < c2 && c2 > c1 && c1 > c0 );
    OFCHECK( c0 <= c0 && c1 <= c2 && c2 >= c2 && c2 >= c0 );
    OFCHECK( c1 == 1 && c1 != 2 && c0 != 1 && c1 < 2 && c0 < 1 && c2 > 1 );
    OFCHECK( c1 <= 1 && c0 <= 1 && c2 >= 2 && !( c0 >= 1 ) );
    OFCHECK( c0 == OFnullopt && c1 != OFnullopt && !( c1 < OFnullopt ) && c1 > OFnullopt );
    OFCHECK( c0 <= OFnullopt && !( c1 <= OFnullopt ) && c0 >= OFnullopt && c1 >= OFnullopt );

    // access the content, also with a default value if disengaged
    OFCHECK( o2.value() == 3 );
    OFCHECK( o2.value_or( 42 ) == 3 );
    OFCHECK( o0.value_or( 42 ) == 42 );
    const OFoptional<OFString> o5;
    OFCHECK( o5.value_or( "default" ) == "default" );

    // assign nullopt (to an engaged and a disengaged object)
    OFoptional<OFString> o6( "a value that is long enough to be allocated on the heap" );
    OFCHECK( !( o6 = OFnullopt ) );
    OFCHECK( !o6 );
    o6 = OFnullopt;
    OFCHECK( !o6 );
    o6 = "another value";
    OFCHECK( o6 && *o6 == "another value" );

#if defined(HAVE_DEFAULT_CONSTRUCTOR_DETECTION_VIA_SFINAE) || defined(_MSC_VER)
    OFStringStream s( "42" );
    o1 = OFnullopt;
    OFCHECK( !o1 );
    OFCHECK( !( s >> o1 ).fail() );
    OFCHECK( o1 && *o1 == 42 );
    s.clear();
    s.str("");
    OFCHECK( s.str().empty() );
    s << o1;
    OFCHECK( s.str() == "42" );
    o1 = OFnullopt;
    s.clear();
    s.str("");
    s << o1;
    OFCHECK( s.str() == "nullopt" );
    s.clear();
    s.str("23");
    s >> o1;
    OFCHECK( o1 && *o1 == 23 );
#endif

    OFoptional<test> o3( 2, OFFalse );
    OFCHECK( o3 && o3->doit() );

#if defined(HAVE_DEFAULT_CONSTRUCTOR_DETECTION_VIA_SFINAE) || defined(_MSC_VER)
    s.clear();
    s.str( "test" );
    // if everything works, this sets the failbit
    OFCHECK( (s >> o3).fail() );

    o3 = OFnullopt;
    OFCHECK( !o3 );

    s.clear();
    OFCHECK( !(s >> o3).fail() ); // no fail, since no-call
    OFCHECK( !o3 );
#endif

    o3.emplace( 0, OFFalse );
    OFCHECK( o3 && o3->doit() );

    int i = 8;
    OFoptional<int&> o4;

    OFCHECK( !o4 );
    o4 = i;
    OFCHECK( o4 );
    *o4 = 19;
    OFCHECK( i == 19 );
    o4.value() = 23;
    OFCHECK( i == 23 );
}
