#pragma once
//	Hopefully leading zeros don't change to octal!
#define VERSION_MAJOR 2026
#define VERSION_MINOR 12
#define VERSION_REVISION 21
#define VERSION_HOUR 22
#define VERSION_MINUTE 49
#define VERSION_BUILD 2249
#define VERSION_BUILD_NUMBER 2249

// Strange thing is the *100 is completely ignored!
//#define VERSION_BUILD (VERSION_HOUR*100)+VERSION_MINUTE

#define STRINGIZE2(s) #s
#define STRINGIZE(s) STRINGIZE2(s)
#define VER_FILE_VERSION            VERSION_MAJOR, VERSION_MINOR, VERSION_REVISION, VERSION_BUILD_NUMBER
#define VER_FILE_VERSION_STR        STRINGIZE(VERSION_MAJOR)        \
                                    "." STRINGIZE(VERSION_MINOR)    \
                                    "." STRINGIZE(VERSION_REVISION) \
                                    "." STRINGIZE(VERSION_BUILD)
#define VER_PRODUCT_VERSION_STR     STRINGIZE(VERSION_MAJOR)        \
                                    "/" STRINGIZE(VERSION_MINOR)    \
                                    "/" STRINGIZE(VERSION_REVISION) \
                                    " " STRINGIZE(VERSION_HOUR)		\
									":" STRINGIZE(VERSION_MINUTE)
#define VER_COPYRIGHT				"© 2009," STRINGIZE(VERSION_MAJOR) " KJ4ERJ"
