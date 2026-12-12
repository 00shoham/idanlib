#include "base.h"

#undef DEBUG

#define LEN 500
#define MAX_DELAY 10

#define WEATHER_READ_TIMEOUT 2.0 /* seconds */
#define WEATHER_READ_MAX_TIMEOUT 10.0 /* seconds */
#define FAN_ON_THRESHOLD 4  /* degrees C warmer measured than target */
#define FAN_OFF_THRESHOLD 1 /* degrees C warmer measured than target */
#define COOL_AIR_DELTA   5  /* degrees C outside cooler than inside */

#define TESTCMD "/bin/bash /usr/local/bin/get-todays-forecast.sh Calgary"
#define TESTCMD_2 "/bin/ls /"

#if 0
/* old style call - preallocate buffers */
int main()
  {
  char **bufs = NULL;
  bufs = SafeCalloc( 2, sizeof(char*), "multi-line-buffer 0" );
  bufs[0] = SafeCalloc( BUFLEN, sizeof(char), "multi-line-buffer 1" );
  bufs[1] = SafeCalloc( BUFLEN, sizeof(char), "multi-line-buffer 2" );
  Notice( "Running [%s]", TESTCMD );
  int err = ReadLinesFromCommand( TESTCMD, bufs, 2, BUFLEN, WEATHER_READ_TIMEOUT, WEATHER_READ_MAX_TIMEOUT );

  double highTemp = INVALID_TEMPERATURE;
  double lowTemp = INVALID_TEMPERATURE;
  if( err==0 && bufs[0][0]!=0 && bufs[1][0]!=0
      && sscanf( bufs[0], "High:%lf", &highTemp )==1
      && sscanf( bufs[1], "Low:%lf", &lowTemp )==1
      && SANE_TEMPERATURE( highTemp )
      && SANE_TEMPERATURE( lowTemp ) )
    {
    Notice( "Forecast is %.1lf low -- %.1lf high", lowTemp, highTemp );
    }
  else
    {
    Warning( "Failed to read weather forecast -- %d - [%s]/[%s]", err, NULLPROTECT( bufs[0] ), NULLPROTECT( bufs[1] ) );
    }

  FREE( bufs[1] );
  FREE( bufs[0] );
  FREE( bufs );

  return 0;
  }
#endif

#if 0
int main()
  {
  char **bufs = NULL;
  int nLines = ReadLinesFromCommandEx( TESTCMD_2, &bufs, BUFLEN, WEATHER_READ_TIMEOUT, WEATHER_READ_MAX_TIMEOUT );
  Notice( "Tried to run [%s] - got %d lines back (or error)\n", TESTCMD_2, nLines );

  if( nLines<=0 )
    Error( "Nothing read back: %d", nLines );

  for( int i=0; i<nLines; ++i )
    printf( "%04d - [%s]\n", i, bufs[i] );

  for( int i=0; i<nLines; ++i )
    FREE( bufs[i] );
  FREE( bufs );

  return 0;
  }
#endif

time_t tStart = 0;

void GotLineCallBack( void* params, char* buf )
  {
  int n = time(NULL)-tStart;
  Notice( "%ds - Read buf: [%s]", n, buf );
  }

void TimeoutCallBack( void* params, pid_t child )
  {
  int n = time(NULL)-tStart;
  Notice( "%ds - Timeout", n );
  }

void CallBetweenReads()
  {
  int n = time(NULL)-tStart;
  Notice( "%ds - between read()s", n );
  }

int main()
  {
  FILE* f = fopen( "/tmp/diagnostic.log", "w" );
  logFileHandle = f;

  tStart = time(NULL);
  int err = AsyncReadFromChildProcessEx(
              "/usr/bin/ssh thermostat@shoham.ca 'tail -f /tmp/random.txt'",
              3,
              NULL,
              GotLineCallBack,
              TimeoutCallBack,
              CallBetweenReads
              );
  if( err )
    fprintf( logFileHandle, "err = %d; errno = %d; strerror = %s\n", err, errno, strerror( errno ) );

  fclose( f );

  return 0;
  }
