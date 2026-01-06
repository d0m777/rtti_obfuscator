#include <windows.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>
#include <filesystem>

int main( int argc, char* argv[ ] )
{
    try
    {
        std::string path = argv[ 1 ];

        std::ifstream fs( path, std::ios::binary );
        if ( !fs )
            throw std::runtime_error( "Failed to open binary" );

        std::stringstream ss;
        ss << fs.rdbuf( );
        std::string contents = ss.str( );

        std::regex reg( R"(\.(\?AV|\?AU)(.+?)@@\0)" );

        std::string output;
        output.reserve( contents.size( ) );

        auto begin = std::sregex_iterator( contents.begin( ), contents.end( ), reg );
        auto end = std::sregex_iterator( );

        size_t last_pos = 0;

        for ( auto it = begin; it != end; ++it )
        {
            std::smatch m = *it;

            auto type_name = m[ 2 ].str( );

            size_t type_name_pos = m.position( 2 );
            size_t type_name_len = m.length( 2 );

            for ( size_t i = 0; i < type_name_len; i++ )
            {
                char c = contents[ type_name_pos + i ];
                if ( isalpha( static_cast< unsigned char >( c ) ) )
                {
                    if ( isupper( c ) )
                        c = 'A' + ( c - 'A' + 5 ) % 26;
                    else
                        c = 'a' + ( c - 'a' + 5 ) % 26;
                }
                else if ( isdigit( static_cast< unsigned char >( c ) ) )
                    c = '0' + ( c - '0' + 5 ) % 10;
                else if ( c == '_' )
                    c = '_';

                contents[ type_name_pos + i ] = c;
            }
        }

        output.append( contents, last_pos, contents.size( ) - last_pos );

        std::filesystem::path p( path );
        auto output_path = p.parent_path( ) / ( p.stem( ).string( ) + p.extension( ).string( ) );

        std::ofstream os( output_path, std::ofstream::trunc | std::ofstream::binary );
        if ( !os.write( output.data( ), output.size( ) ) )
            throw std::runtime_error( "File already in use " + output_path.string( ) );
        else
        {
            std::cout << "[+] Obfuscated rtti!";
            system( "pause" );
        }
    }
    catch ( std::exception& e )
    {
        std::cout << e.what( ) << std::endl;
        system( "pause" );
        return 1;
    }

    return 0;
}