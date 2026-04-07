
#include <stdlib.h>
#include <stdio.h>

#define HDR_CNT 6
static const char *HEADERS[ HDR_CNT ] = 
{
"\n",
"package charset_pkg;\n",
"\n",
"\tlocalparam logic [ 7:0 ]\n",
"\t\tCHARSET [ 0:63 ] =\n",
"\t{\n",
};

#define FTR_CNT 4
static const char *FOOTERS[ FTR_CNT ] =
{
"\t};\n",
"\n",
"endpackage: charset_pkg\n",
"\n",
};

void
print_char_sv( const char c, FILE *f )
{
	fprintf(
		f,
		"\t\t8'h%02x, // %c\n",
		c, c
	);
}

int
main()
{

	const char *CHARSET_PATH = "../sv/charset_pkg.sv";
	FILE *chrset_f = fopen( CHARSET_PATH, "w" );
	if ( !chrset_f )
	{
		fprintf( stderr, "Unable to open charset output file" );
		return 2;
	}

	for ( int i=0; i<HDR_CNT; ++i )
	{
		fprintf( chrset_f, "%s", HEADERS[ i ] );
	}

	for ( char c='A'; c<='Z'; ++c )
	{
		print_char_sv( c, chrset_f );
	}
	for ( char c='a'; c<='z'; ++c )
	{
		print_char_sv( c, chrset_f );
	}
	for ( char c='0'; c<='9'; ++c )
	{
		print_char_sv( c, chrset_f );
	}
	print_char_sv( '+', chrset_f );
	print_char_sv( '/', chrset_f );


	for ( int i=0; i<FTR_CNT; ++i )
	{
		fprintf( chrset_f, "%s", FOOTERS[ i ] );
	}

	fclose( chrset_f );	

}

