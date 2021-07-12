#include <string>
#include "stringhelper.h"
#include "tangible_filesystem.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			/// <summary>
			/// Performs transformation of shaefiles, images and grids from one coordinate system to another
			/// </summary>
			class CoordinateTransformation
			{
		//		#region Reprojection generic
				/// <summary>
				/// Reprojects layer of undefined type
				/// </summary>
				/// <param name="filename">Filename of layer to reproject. A changed name will be returned when new file was created</param>
				/// <param name="projection">New projection</param>
				/// <param name="inPlace">Whether new files should be written</param>
				/// <param name="report">A reference to report form</param>
				/// <returns>True on success and false otherwise</returns>
			public:
				static TestingResult *ReprojectLayer(const std::wstring &filename, std::wstring &newFilename, MapWinGIS::GeoProjection *projection, frmTesterReport *callback);

				/// <summary>
				/// Reprojects layer of undefined type
				/// </summary>
				/// <param name="filename">Filename of layer to reproject. A changed name will be returned when new file was created</param>
				/// <param name="projection">New projection</param>
				/// <param name="inPlace">Whether new files should be written</param>
				/// <param name="report">A reference to report form</param>
				/// <returns>True on success and false otherwise</returns>
				static TestingResult *ReprojectLayer(LayerSource *layer, LayerSource *&newLayer, MapWinGIS::GeoProjection *projection, frmTesterReport *report);
		//		#endregion

		//		#region Shapefile reprojection
				/// <summary>
				/// Reprojects a shapefile
				/// </summary>
				/// <param name="grid">Shapefile object to reproject</param>
				/// <param name="inPlace">Whether reprojected file should replace the initial one</param>
				/// <returns>True on success and false otherwise</returns>
				static TestingResult *Reproject(MapWinGIS::Shapefile *sfSource, MapWinGIS::Shapefile *&sfNew, MapWinGIS::GeoProjection *projection, frmTesterReport *report);
		//		#endregion

		//		#region Grid reprojection
				/// <summary>
				/// Reprojects a grid
				/// </summary>
				/// <param name="grid">Grid object to reproject</param>
				/// <param name="inPlace">Whether reprojected file should replace the initial one</param>
				/// <returns>True on success and false otherwise</returns>
				static TestingResult *Reproject(MapWinGIS::Grid *grid, MapWinGIS::Grid *&gridNew, MapWinGIS::GeoProjection *projection, frmTesterReport *report);
		//		#endregion

		//		#region Image reprojection
				/// <summary>
				/// Reprojects image
				/// </summary>
				static TestingResult *Reproject(MapWinGIS::Image *image, MapWinGIS::Image *&imageNew, MapWinGIS::GeoProjection *projection, frmTesterReport *report);
		//		#endregion

		//		#region Substitute Filename
				/// <summary>
				/// Gets filename with correct projection suffix included in it
				/// It's used to serach for substitute file, or to create reprojected file
				/// </summary>
				/// <returns></returns>
				static std::wstring FilenameWithProjectionSuffix(const std::wstring &filename, MapWinGIS::GeoProjection *oldProjection, MapWinGIS::GeoProjection *newProjection);

				/// <summary>
				/// Projection name is written as suffix to the filename in case of reprojection.
				/// Let's try to find file with the same name, but correct suffix for projection.
				/// It's assumed here that projection for the layer passed doesn't match the project one.
				/// </summary>
				static bool SeekSubstituteFile(LayerSource *layer, MapWinGIS::GeoProjection *targetProjection, LayerSource *&newLayer);

				/// <summary>
				/// Returns new filename and ensures that such file doesn't exist. 
				/// Adds index if necessary.
				/// </summary>
				static std::wstring GetSafeNewName(const std::wstring &filename);
		//		#endregion
			};
		}
	}
}

//stringhelper.h:

//----------------------------------------------------------------------------------------
//	Copyright © 2004 - 2018 Tangible Software Solutions, Inc.
//	This class can be used by anyone provided that the copyright notice remains intact.
//
//	This class is used to replace some string methods, including
//	conversions to or from strings.
//----------------------------------------------------------------------------------------
#include <string>
#include <sstream>
#include <vector>
#include <exception>

class StringHelper
{
public:
	static std::wstring toLower(std::wstring source)
	{
		std::transform(source.begin(), source.end(), source.begin(), std::tolower);
		return source;
	}

	static std::wstring toUpper(std::wstring source)
	{
		std::transform(source.begin(), source.end(), source.begin(), std::toupper);
		return source;
	}

	static std::wstring trimStart(std::wstring source, const std::wstring &trimChars = L" \t\n\r\v\f")
	{
		return source.erase(0, source.find_first_not_of(trimChars));
	}

	static std::wstring trimEnd(std::wstring source, const std::wstring &trimChars = L" \t\n\r\v\f")
	{
		return source.erase(source.find_last_not_of(trimChars) + 1);
	}

	static std::wstring trim(std::wstring source, const std::wstring &trimChars = L" \t\n\r\v\f")
	{
		return trimStart(trimEnd(source, trimChars), trimChars);
	}

	static std::wstring replace(std::wstring source, const std::wstring &find, const std::wstring &replace)
	{
		size_t pos = 0;
		while ((pos = source.find(find, pos)) != std::string::npos)
		{
			source.replace(pos, find.length(), replace);
			pos += replace.length();
		}
		return source;
	}

	static bool startsWith(const std::wstring &source, const std::wstring &value)
	{
		if (source.length() < value.length())
			return false;
		else
			return source.compare(0, value.length(), value) == 0;
	}

	static bool endsWith(const std::wstring &source, const std::wstring &value)
	{
		if (source.length() < value.length())
			return false;
		else
			return source.compare(source.length() - value.length(), value.length(), value) == 0;
	}

	static std::vector<std::wstring> split(const std::wstring &source, wchar_t delimiter)
	{
		std::vector<std::wstring> output;
		std::wistringstream ss(source);
		std::wstring nextItem;

		while (std::getline(ss, nextItem, delimiter))
		{
			output.push_back(nextItem);
		}

		return output;
	}

	template<typename T>
	static std::wstring toString(const T &subject)
	{
		std::wostringstream ss;
		ss << subject;
		return ss.str();
	}

	template<typename T>
	static T fromString(const std::wstring &subject)
	{
		std::wistringstream ss(subject);
		T target;
		ss >> target;
		return target;
	}

	static bool isEmptyOrWhiteSpace(const std::wstring &source)
	{
		if (source.length() == 0)
			return true;
		else
		{
			for (int index = 0; index < source.length(); index++)
			{
				if (!std::isspace(source[index]))
					return false;
			}

			return true;
		}
	}

	template<typename T>
	static std::wstring formatSimple(const std::wstring &input, T arg0)
	{
		std::wostringstream ss;
		int lastCloseBrace = -1;
		int openBrace = -1;
		while ((openBrace = input.find(L'{', openBrace + 1)) > -1)
		{
			if (openBrace + 1 < input.length())
			{
				if (input[openBrace + 1] == L'{')
				{
					openBrace++;
					continue;
				}

				int closeBrace = input.find(L'}', openBrace + 1);
				if (closeBrace > -1)
				{
					ss << input.substr(lastCloseBrace + 1, openBrace - lastCloseBrace - 1);
					lastCloseBrace = closeBrace;

					std::wstring index = trim(input.substr(openBrace + 1, closeBrace - openBrace - 1));
					if (index == L"0")
						ss << arg0;
					else
						throw std::runtime_error("Only simple positional format specifiers are handled by the 'formatSimple' helper method.");
				}
			}
		}

		if (lastCloseBrace + 1 < input.length())
			ss << input.substr(lastCloseBrace + 1);

		return ss.str();
	}

	template<typename T1, typename T2>
	static std::wstring formatSimple(const std::wstring &input, T1 arg0, T2 arg1)
	{
		std::wostringstream ss;
		int lastCloseBrace = -1;
		int openBrace = -1;
		while ((openBrace = input.find(L'{', openBrace + 1)) > -1)
		{
			if (openBrace + 1 < input.length())
			{
				if (input[openBrace + 1] == L'{')
				{
					openBrace++;
					continue;
				}

				int closeBrace = input.find(L'}', openBrace + 1);
				if (closeBrace > -1)
				{
					ss << input.substr(lastCloseBrace + 1, openBrace - lastCloseBrace - 1);
					lastCloseBrace = closeBrace;

					std::wstring index = trim(input.substr(openBrace + 1, closeBrace - openBrace - 1));
					if (index == L"0")
						ss << arg0;
					else if (index == L"1")
						ss << arg1;
					else
						throw std::runtime_error("Only simple positional format specifiers are handled by the 'formatSimple' helper method.");
				}
			}
		}

		if (lastCloseBrace + 1 < input.length())
			ss << input.substr(lastCloseBrace + 1);

		return ss.str();
	}

	template<typename T1, typename T2, typename T3>
	static std::wstring formatSimple(const std::wstring &input, T1 arg0, T2 arg1, T3 arg2)
	{
		std::wostringstream ss;
		int lastCloseBrace = -1;
		int openBrace = -1;
		while ((openBrace = input.find(L'{', openBrace + 1)) > -1)
		{
			if (openBrace + 1 < input.length())
			{
				if (input[openBrace + 1] == L'{')
				{
					openBrace++;
					continue;
				}

				int closeBrace = input.find(L'}', openBrace + 1);
				if (closeBrace > -1)
				{
					ss << input.substr(lastCloseBrace + 1, openBrace - lastCloseBrace - 1);
					lastCloseBrace = closeBrace;

					std::wstring index = trim(input.substr(openBrace + 1, closeBrace - openBrace - 1));
					if (index == L"0")
						ss << arg0;
					else if (index == L"1")
						ss << arg1;
					else if (index == L"2")
						ss << arg2;
					else
						throw std::runtime_error("Only simple positional format specifiers are handled by the 'formatSimple' helper method.");
				}
			}
		}

		if (lastCloseBrace + 1 < input.length())
			ss << input.substr(lastCloseBrace + 1);

		return ss.str();
	}
};

//tangible_filesystem.h:

//----------------------------------------------------------------------------------------
//	Copyright © 2004 - 2018 Tangible Software Solutions, Inc.
//	This class can be used by anyone provided that the copyright notice remains intact.
//
//	This class is used to replace some static .NET file and folder method calls
//	with std::filesystem method calls.
//----------------------------------------------------------------------------------------
#include <string>
#include <filesystem>

class FileSystem
{
public:
	static void createDirectory(const std::wstring &path)
	{
		std::filesystem::create_directory(pathFromString(path));
	}

	static bool fileExists(const std::wstring &path)
	{
		return std::filesystem::is_regular_file(pathFromString(path));
	}

	static bool directoryExists(const std::wstring &path)
	{
		return std::filesystem::is_directory(pathFromString(path));
	}

	static std::wstring combine(const std::wstring &path1, const std::wstring &path2)
	{
		return (pathFromString(path1) / pathFromString(path2)).generic_wstring();
	}

	static bool isPathRooted(const std::wstring &path)
	{
		return pathFromString(path).has_root_path();
	}

	static std::wstring getFullPath(const std::wstring &path)
	{
		return std::filesystem::absolute(pathFromString(path)).generic_wstring();
	}

	static std::wstring getFileName(const std::wstring &path)
	{
		return std::filesystem::path(pathFromString(path)).filename().generic_wstring();
	}

	static std::wstring getDirectoryName(const std::wstring &path)
	{
		return std::filesystem::path(pathFromString(path)).parent_path().generic_wstring();
	}

	static std::wstring getCurrentDirectory()
	{
		return std::filesystem::current_path().generic_wstring();
	}

	static void copyFile(const std::wstring &path1, const std::wstring &path2)
	{
		std::filesystem::copy_file(pathFromString(path1), pathFromString(path2));
	}

	static void renamePath(const std::wstring &path1, const std::wstring &path2)
	{
		std::filesystem::rename(pathFromString(path1), pathFromString(path2));
	}

	static wchar_t preferredSeparator()
	{
		return std::filesystem::path::preferred_separator;
	}

private:
	static std::filesystem::path pathFromString(const std::wstring &path)
	{
		return std::filesystem::path(&path[0]);
	}
};