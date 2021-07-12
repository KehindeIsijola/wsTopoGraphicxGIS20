#include <string>
#include <stdexcept>
#include "exceptionhelper.h"
#include "stringhelper.h"

// MapWindow.Controls.Projections.MismatcTester
// Author: Sergei Leschinski
// Created: 20 July 2011

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			using namespace MapWindow::Interfaces;

			/// <summary>
			/// Possible results of testing
			/// </summary>
			enum class TestingResult
			{
				/// <summary>
				/// Object is ok or user has ignored the mismatch
				/// </summary>
				Ok = 0,
				/// <summary>
				/// File should be skipped
				/// </summary>
				SkipFile = 1,
				/// <summary>
				/// Operatio should be canceled
				/// </summary>
				CancelOperation = 2,
				/// <summary>
				/// Error occured while processing
				/// </summary>
				Error = 3,
				/// <summary>
				/// The layer object was substituted by another file
				/// </summary>
				Substituted = 4
			};

			/// <summary>
			/// A class to handle various projection mismatch scenarious while adding a layer to the map
			/// </summary>
			class MismatchTester
			{
		//		#region Declaration

				// Reference to MapWindow
			private:
				MapWindow::Interfaces::IMapWin *m_mapWin = nullptr;

				// a from to show report in
				frmTesterReport *m_report = new frmTesterReport();

				// prevents showing the dialog for the group of files when the user don't want to        
				bool m_usePreviousAnswerMismatch = false;

				// prevents showing the dialog for the group of files when the user don't want to        
				bool m_usePreviousAnswerAbsence = false;

		//		#endregion

		//		#region Constructor
				/// <summary>
				/// Creates a new instance of MismatchTester class
				/// </summary>
			public:
				MismatchTester(MapWindow::Interfaces::IMapWin *mapWin);
		//		#endregion

		//		#region Properties
				/// <summary>
				/// Gets the list of files where projection mismatch happened (or projction absence)
				/// </summary>
				int getFileCount() const;
		//		#endregion

		//		#region Report methods
				void ShowReprojectionProgress(MapWinGIS::GeoProjection *proj);

				void ShowReport(MapWinGIS::GeoProjection *proj);

				void HideProgress();
		//		#endregion

		//		#region Testing

				/// <summary>
				/// Tests projection of a single layer, type of layer is determined by extention
				/// </summary>
				TestingResult TestLayer(const std::wstring &filename, std::wstring &newName);

				/// <summary>
				/// Tests projection of a single layer
				/// </summary>
				/// <param name="layer">Shapefile or grid object</param>
				/// <param name="mapWin">Reference to MapWindow</param>
				TestingResult TestLayer(LayerSource *layer, LayerSource *&newLayer);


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

//exceptionhelper.h:

#include <exception>

class NullReferenceException : public std::exception
{
private:
    std::string msg;

public:
    NullReferenceException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};