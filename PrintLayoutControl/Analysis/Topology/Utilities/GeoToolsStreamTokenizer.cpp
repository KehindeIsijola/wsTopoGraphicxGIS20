#include "GeoToolsStreamTokenizer.h"

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace MapWindow::Data::IO;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Utilities
			{

				GeoToolsStreamTokenizer::GeoToolsStreamTokenizer(TextReader ^reader, bool ignoreWhitespace)
				{
					if (reader == nullptr)
					{
						throw gcnew ArgumentNullException("reader");
					}
					_reader = reader;
					_ignoreWhitespace = ignoreWhitespace;
				}

				int GeoToolsStreamTokenizer::LineNumber::get()
				{
					return _lineNumber;
				}

				int GeoToolsStreamTokenizer::Column::get()
				{
					return _colNumber;
				}

				double GeoToolsStreamTokenizer::GetNumericValue()
				{
					String ^number = this->GetStringValue();
					if (this->GetTokenType() == TokenType::Number)
					{
						return double::Parse(number);
					}
					throw gcnew Exception(String::Format("The token '{0}' is not a number at line {1} column {2}.", number, this->LineNumber, this->Column));

				}

				String ^GeoToolsStreamTokenizer::GetStringValue()
				{
					return _currentToken;
				}

				TokenType ^GeoToolsStreamTokenizer::GetTokenType()
				{
					return _currentTokenType;
				}

				TokenType ^GeoToolsStreamTokenizer::NextToken(bool ignoreWhitespace)
				{
					TokenType ^nextTokenType;
					if (ignoreWhitespace)
					{
						 nextTokenType = NextNonWhitespaceToken();
					}
					else
					{
						nextTokenType = NextTokenAny();
					}
					return nextTokenType;
				}

				TokenType ^GeoToolsStreamTokenizer::NextToken()
				{
					return NextToken(_ignoreWhitespace);
				}

				TokenType ^GeoToolsStreamTokenizer::NextTokenAny()
				{
					TokenType ^nextTokenType = TokenType::Eof;
					array<Char> ^chars = gcnew array<Char>(1);
					_currentToken = String::Empty;
					_currentTokenType = TokenType::Eof;
					int finished = _reader->Read(chars,0,1);

					bool isNumber = false;
					bool isWord = false;
					array<Byte> ^ba = nullptr;
					ASCIIEncoding ^AE = gcnew ASCIIEncoding();
					array<Char> ^ascii = nullptr;
					Char currentCharacter;
					Char nextCharacter;
					while (finished != 0)
					{
						// convert int to char
						ba = gcnew array<Byte>{safe_cast<Byte>(_reader->Peek())};
						ascii = AE->GetChars(ba);
						currentCharacter = chars[0];
						nextCharacter = ascii[0];
						_currentTokenType = GetType(currentCharacter);
						nextTokenType = GetType(nextCharacter);

						// handling of words with _
						if (isWord && currentCharacter == '_')
						{
							_currentTokenType = TokenType::Word;
						}
						// handing of words ending in numbers
						if (isWord && _currentTokenType == TokenType::Number)
						{
							_currentTokenType = TokenType::Word;
						}

						if (_currentTokenType == TokenType::Word && nextCharacter == '_')
						{
							// enable words with _ inbetween
							nextTokenType = TokenType::Word;
							isWord = true;
						}
						if (_currentTokenType == TokenType::Word && nextTokenType == TokenType::Number)
						{
							// enable words ending with numbers
							nextTokenType = TokenType::Word;
							isWord = true;
						}

						// handle negative numbers
						if (currentCharacter == '-' && nextTokenType == TokenType::Number && isNumber == false)
						{
							_currentTokenType = TokenType::Number;
							nextTokenType = TokenType::Number;
						}

						// this handles numbers with a decimal point
						if (isNumber && nextTokenType == TokenType::Number && currentCharacter == '.')
						{
							_currentTokenType = TokenType::Number;
						}
						if (_currentTokenType == TokenType::Number && nextCharacter == '.' && isNumber == false)
						{
							nextTokenType = TokenType::Number;
							isNumber = true;
						}

						_colNumber++;
						if (_currentTokenType == TokenType::Eol)
						{
							_lineNumber++;
							_colNumber = 1;
						}

						_currentToken = _currentToken + currentCharacter;
						if (_currentTokenType != nextTokenType)
						{
							 finished = 0;
						}
						else if (_currentTokenType == TokenType::Symbol && currentCharacter != '-')
						{
							 finished = 0;
						}
						else
						{
							finished = _reader->Read(chars,0,1);
						}
					}
					return _currentTokenType;
				}

				TokenType ^GeoToolsStreamTokenizer::GetType(Char character)
				{
					if (Char::IsDigit(character))
					{
						return TokenType::Number;
					}
					else if (Char::IsLetter(character))
					{
						return TokenType::Word;
					}
					else if (character == '\n')
					{
						return TokenType::Eol;
					}
					else if (Char::IsWhiteSpace(character) || Char::IsControl(character))
					{
						return TokenType::Whitespace;
					}
					else // (Char.IsSymbol(character))
					{
						return TokenType::Symbol;
					}
				}

				TokenType ^GeoToolsStreamTokenizer::NextNonWhitespaceToken()
				{

					TokenType ^tokentype = this->NextTokenAny();
					while (tokentype == TokenType::Whitespace || tokentype == TokenType::Eol)
					{
						tokentype = this->NextTokenAny();
					}
					return tokentype;
				}
			}
		}
	}
}
