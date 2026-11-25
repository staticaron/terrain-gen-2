#pragma once

#include <filesystem>

namespace TR
{
	class FileReader
	{
	public:
		static std::string GetFileContents( const std::filesystem::path& filepath );

	private:
	private:
	};
}
