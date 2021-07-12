#pragma once

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll for the MapWindow 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace MapWindow::PluginInterfaces;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Logging
		{
			private ref class FileLogger : Object, ILogger
			{

			private:
				String ^_debugFile;
				int _key = 0;

				/// <summary>
				/// If this is something other than null, then the debug messages will be appended to this file.
				/// </summary>
			public:
				property String ^DebugFile
				{
					virtual String ^get();
					virtual void set(String ^value);
				}

				#pragma region ILogHandler Members

				/// <summary>
				/// An exception was thrown, so this will post the stack trace and message to debug
				/// </summary>
				/// <param name="ex"></param>
				virtual void Exception(System::Exception ^ex);

				/// <summary>
				/// This handles the situation where a public method has been entered
				/// </summary>
				/// <param name="MethodName">The method name</param>
				/// <param name="Parameters">The list of parameters</param>
				virtual void PublicMethodEntered(String ^MethodName, List<String^> ^Parameters);

				/// <summary>
				/// This handles the situation where a public method has been left
				/// </summary>
				/// <param name="MethodName">The method name of the function being left</param>
				virtual void PublicMethodLeft(String ^MethodName);

				/// <summary>
				/// Handles the situation where a status message has been posted
				/// </summary>
				/// <param name="Message">The status message text</param>
				virtual void Status(String ^Message);

				/// <summary>
				/// This isn't really used because this saves data to a file
				/// </summary>
				/// <param name="baseMessage"></param>
				/// <param name="percent"></param>
				/// <param name="message"></param>
				virtual void Progress(String ^baseMessage, int percent, String ^message);


				/// <summary>
				/// Handles the situation where a simple messagebox where only a message was specified
				/// was shown to the user.  It also shows the result that the user pressed.
				/// </summary>
				/// <param name="MessageText">The message text</param>
				/// <param name="result">The boolean result</param>
				virtual void MessageBoxShown(String ^MessageText, System::Windows::Forms::DialogResult ^result);
				/// <summary>
				/// This method allows the logger to recieve information about input boxes that were shown
				/// as well as the values enterred into them and the result.
				/// </summary>
				/// <param name="MessageText">The string message that appeared on the InputBox</param>
				/// <param name="result">The ystem.Windows.Forms.DialogResult describing if the value was cancelled </param>
				/// <param name="value">The string containing the value entered.</param>
				virtual void InputBoxShown(String ^MessageText, System::Windows::Forms::DialogResult ^result, String ^value);

				#pragma endregion

				// I'm not currently using this code, but it is high teck so I left it here for possible future thoughts.
			private:
				static String ^MethodCallingLogger();





				/// <summary>
				/// Provides a description of this Logger
				/// </summary>
			public:
				property String ^Description
				{
					String ^get();
				}

				/// <summary>
				/// This allows us to retrieve this logger from the Manager when we wish to remove it.
				/// </summary>
				property int Key
				{
					int get();
					void set(int value);
				}


			};
		}
	}
}
