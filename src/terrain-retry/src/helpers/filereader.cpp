#include "helpers/filereader.hpp"

#include "logger.hpp"

#include <fstream>

namespace TR
{
	std::string FileReader::GetFileContents( const std::filesystem::path& filepath )
	{
		std::ifstream file( filepath.c_str() );
		ASSERT( file.is_open(), "Failed to open shader file @ {}", filepath.c_str() );

		std::stringstream ss;

		std::string line;
		while ( std::getline( file, line ) )
			ss << line << "\n";

		return ss.str();
	}
}
