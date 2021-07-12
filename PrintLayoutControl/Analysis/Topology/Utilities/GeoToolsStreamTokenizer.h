#pragma once

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::IO;
using namespace System::Text;

using namespace MapWindow::Data::IO;

// http://java.sun.com/j2se/1.4/docs/api/java/io/StreamTokenizer.html
// a better implementation could be written. Here is a good Java implementation of StreamTokenizer.
// http://www.flex-compiler.lcs.mit.edu/Harpoon/srcdoc/java/io/StreamTokenizer.html
// a C# StringTokenizer
// http://sourceforge.net/snippet/detail.php?type=snippet&id=101171

// Diego Guidi says:    for my port i have used the RTools.Util.StreamTokenized, and seems very powerful!
//                      this code is present only for compatibility with GeoTools.NET code.                        

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Utilities
			{
				/// <summary>
				/// The StreamTokenizer class takes an input stream and parses it into "tokens", 
				/// allowing the tokens to be read one at a time. 
				/// The parsing process is controlled by a table and a number of flags that can be set to various states. 
				/// The stream tokenizer can recognize identifiers, numbers, quoted strings, and various comment style.
				/// </summary>
				/// <remarks>
				/// This is a crude c# implementation of Java's 
				/// <a href="http://java.sun.com/products/jdk/1.2/docs/api/java/io/StreamTokenizer.html">StreamTokenizer</a> class.
				/// </remarks>
				[Obsolete("This class is only for GeoTools.NET code compatibility: use RTools.Util.StreamTokenizer instead.")]
				public ref class GeoToolsStreamTokenizer
				{
				private:
					TokenType ^_currentTokenType;
					TextReader ^_reader;
					String ^_currentToken;
					bool _ignoreWhitespace = false;
					int _lineNumber = 1;
					int _colNumber = 1;

					/// <summary>
					/// Initializes a new instance of the StreamTokenizer class.
					/// </summary>
					/// <param name="reader">A TextReader with some text to read.</param>
					/// <param name="ignoreWhitespace">Flag indicating whether whitespace should be ignored.</param>
				public:
					GeoToolsStreamTokenizer(TextReader ^reader, bool ignoreWhitespace);

					/// <summary>
					/// The current line number of the stream being read.
					/// </summary>
					property int LineNumber
					{
						int get();
					}

					/// <summary>
					/// The current column number of the stream being read.
					/// </summary>
					property int Column
					{
						int get();
					}

					/// <summary>
					/// If the current token is a number, this field contains the value of that number. 
					/// </summary>
					/// <remarks>
					/// If the current token is a number, this field contains the value of that number. The current token is a number when the value of the ttype field is TT_NUMBER.
					/// </remarks>
					/// <exception cref="FormatException">Current token is not a number in a valid format.</exception>
					double GetNumericValue();

					/// <summary>
					/// If the current token is a word token, this field contains a string giving the characters of the word token. 
					/// </summary>
					String ^GetStringValue();

					/// <summary>
					/// Gets the token type of the current token.
					/// </summary>
					/// <returns></returns>
					TokenType ^GetTokenType();

					/// <summary>
					/// Returns the next token.
					/// </summary>
					/// <param name="ignoreWhitespace">Determines is whitespace is ignored. True if whitespace is to be ignored.</param>
					/// <returns>The TokenType of the next token.</returns>
					TokenType ^NextToken(bool ignoreWhitespace);

					/// <summary>
					/// Returns the next token.
					/// </summary>
					/// <returns>The TokenType of the next token.</returns>
					TokenType ^NextToken();

					/// <summary>
					/// 
					/// </summary>
					/// <returns></returns>
				private:
					TokenType ^NextTokenAny();

					/// <summary>
					/// Determines a characters type (e.g. number, symbols, character).
					/// </summary>
					/// <param name="character">The character to determine.</param>
					/// <returns>The TokenType the character is.</returns>
					TokenType ^GetType(Char character);

					/// <summary>
					/// Returns next token that is not whitespace.
					/// </summary>
					/// <returns></returns>
					TokenType ^NextNonWhitespaceToken();
				};
			}
		}
	}
}
