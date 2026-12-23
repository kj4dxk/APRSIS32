// Build with the same x86 compiler and parse.obj as APRSIS32.
// Optionally pipe APRSConnect TNC2 position frames on stdin for replay.
#include <windows.h>
#include <stdio.h>
#include <string>
#include <cassert>
#include "parsedef.h"
#include "parse.h"
#include "ScrollerInput.h"

extern "C" void TraceLogThread(const char*, int, const char*, ...) {}

static void replay(std::string line)
{
    APRS_PARSED_INFO_S p = {};
    std::string original = line;
    assert(parse_full_aprs(&original[0], &p));
    assert(p.Path.TCPIP && !*p.thirdCall);
    assert(!ScrollerAcceptsInput(false,true,false,false,false,false));
    std::string source = p.srcCall;
    std::string rf = "N1IGT>APRS:}" + line.substr(0,line.find(',')) +
                     ",TCPIP,N1IGT*" + line.substr(line.find(':'));
    APRS_PARSED_INFO_S wrapped = {};
    assert(parse_full_aprs(&rf[0], &wrapped));
    assert(source == wrapped.srcCall && !strcmp("N1IGT", wrapped.thirdCall));
    assert(ScrollerAcceptsInput(false,true,false,true,false,false));
    assert(!ScrollerAcceptsInput(false,true,false,false,false,false));
}

int main()
{
    char malformed[]="N0ABC>APSTKI,TCPIP*,qAS,N0ABC-GM:}bad";
    APRS_PARSED_INFO_S bad={};
    assert(!parse_full_aprs(malformed,&bad));
    assert(!ScrollerAcceptsInput(false,true,false,false,false,false));
    assert(ScrollerAcceptsInput(false,true,false,true,false,false));
    assert(!ScrollerAcceptsInput(false,false,true,false,true,false));
    assert(ScrollerAcceptsInput(true,true,true,false,true,false));
    assert(!ScrollerAcceptsInput(true,true,true,true,false,true));
    assert(ScrollerAcceptsInput(false,false,false,false,false,false));
    replay("N0ABC>APSTKI,TCPIP*,qAS,N0ABC-GM:=3900.00N/08400.00W-via https://aprsconnect.com");
    char line[1024];
    int count=0;
    while(fgets(line,sizeof(line),stdin)) {
        line[strcspn(line,"\r\n")]=0;
        replay(line);
        ++count;
    }
    printf("PASS scroller policy, malformed and third-party cases, %d additional replay pairs\n",count);
}
