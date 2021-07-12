#pragma once

#include "ILogManager.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ILogManager; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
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
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/25/2008 9:05:29 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::PluginInterfaces;
using namespace TopoGraphicxGIS::Main;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// This component allows customization of how log messages are sent
		/// </summary>
		public ref class LogManager : ILogManager
		{
			#pragma region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
		private:
			IContainer ^components;

			// the actual collection of ILoggers
			initonly IDictionary<int, ILogger^> ^_loggers;

			// A list of places to potentially add data from
			List<String^> ^_directories;



			// incrememnts so that each addition increments the active key.
			int _currentKey = 0;
			#pragma endregion


			#pragma region Public Fields

			/// <summary>
			/// This ensures that there will always be some kind of log manager.
			/// When a new LogManager is created, this static is set to be that instance.
			/// Controlling the DefaultLogManager will control which log manager
			/// is actively in use.
			/// </summary>
		public:
			static ILogManager ^DefaultLogManager = gcnew LogManager();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the LogManager.
			/// </summary>
			LogManager();



			#pragma endregion

			/// <summary>
			/// 
			/// </summary>
			property IContainer ^Components1
			{
				IContainer ^get();
			}

			/// <summary>
			/// To begin logging, create an implementation of the ILogHandler interface,
			/// or use the DefaultLogger class that is already implemented in this project.
			/// Then, call this function to add that logger to the list of active loggers.
			/// This function will return an integer key that you can use to keep track
			/// of your specific logger.
			/// </summary>
			virtual int AddLogger(ILogger ^Logger) sealed;

			/// <summary>
			/// The key specified here is the key that was returned by the AddLogger method.
			/// </summary>
			/// <param name="Key">The integer key of the logger to remove.</param>
			/// <returns>True if the logger was successfully removed, or false if the key could not be found</returns>
			/// <exception cref="System.ArgumentNullException">key is null</exception>
			virtual bool RemoveLogger(int Key) sealed;

			/// <summary>
			/// Adds all the loggers from directories.
			/// </summary>
			/// <returns></returns>
			virtual List<ILogger^> ^AddLoggersFromDirectories() sealed;

			/// <summary>
			/// The Complete exception is passed here.  To get the stack
			/// trace, be sure to call ex.ToString().
			/// </summary>
			/// <param name="ex">The exception that was thrown by TopoGraphicxGIS.</param>
			virtual void Exception(System::Exception ^ex) sealed;

			/// <summary>
			/// This event will allow the registering of an entrance into a public Method of a "tools" related
			/// action to register its entrance into a function as well as logging the parameter names
			/// and a type specific indicator of their value.
			/// </summary>
			/// <param name="MethodName">The string name of the method</param>
			/// <param name="Parameters">The List&lt;string&gt; of Parameter names and string form values</param>
			virtual void PublicMethodEntered(String ^MethodName, List<String^> ^Parameters) sealed;

			/// <summary>
			/// This event will allow the registering of the exit from each public method
			/// </summary>
			/// <param name="MethodName">The Method name of the method being left</param>
			virtual void PublicMethodLeft(String ^MethodName) sealed;

			/// <summary>
			/// A status message was sent.  Complex methods that have a few major steps will
			/// call a status message to show which step the process is in.  Loops will call
			/// the progress method instead.
			/// </summary>
			/// <param name="Message">The string message that was posted.</param>
			virtual void Status(String ^Message) sealed;


			/// <summary>
			/// A progress message, generally as part of a long loop was sent.  It is a bad
			/// idea to log these to a file as there may be thousands of them.
			/// </summary>
			/// <param name="baseMessage">The status part of the progress message with no percent information</param>
			/// <param name="percent">The integer percent from 0 to 100</param>
			/// <param name="message">The complete message, showing both status and completion percent</param>
			void Progress(String ^baseMessage, int percent, String ^message);

			/// <summary>
			/// This is called by each of the LogMessageBox methods automatically, but if the user wants to use
			/// a custom messagebox and then log the message and result directly this is the technique.
			/// </summary>
			/// <param name="text">The string text of the message that needs to be logged.</param>
			/// <param name="result">The dialog result from the shown messagebox.</param>
			virtual void LogMessage(String ^text, DialogResult ^result) sealed;

			/// <summary>
			/// This method echoes information about input boxes to all the loggers.
			/// </summary>
			/// <param name="text">The string message that appeared on the InputBox</param>
			/// <param name="result">The ystem.Windows.Forms.DialogResult describing if the value was cancelled </param>
			/// <param name="value">The string containing the value entered.</param>
			virtual void LogInput(String ^text, DialogResult ^result, String ^value) sealed;

			#pragma region MessageBox Overloads


			#pragma region With Owner


			// 2
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="owner">An implementation of the System.Windows.Forms.IWin32Window that will own the modal form dialog box.</param>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(IWin32Window ^owner, String ^text) sealed;

			// 4
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="owner">An implementation of the System.Windows.Forms.IWin32Window that will own the modal form dialog box.</param>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <param name="caption">The text to display in the title bar of the MessageBox</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(IWin32Window ^owner, String ^text, String ^caption) sealed;

			// 6
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="owner">An implementation of the System.Windows.Forms.IWin32Window that will own the modal form dialog box.</param>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <param name="caption">The text to display in the title bar of the MessageBox</param>
			/// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(IWin32Window ^owner, String ^text, String ^caption, MessageBoxButtons ^buttons) sealed;

			// 8
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="owner">An implementation of the System.Windows.Forms.IWin32Window that will own the modal form dialog box.</param>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <param name="caption">The text to display in the title bar of the MessageBox</param>
			/// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			/// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(IWin32Window ^owner, String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon) sealed;

			// 10
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="owner">An implementation of the System.Windows.Forms.IWin32Window that will own the modal form dialog box.</param>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <param name="caption">The text to display in the title bar of the MessageBox</param>
			/// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			/// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			/// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(IWin32Window ^owner, String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon, MessageBoxDefaultButton ^defaultButton) sealed;

			// 12
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="owner">An implementation of the System.Windows.Forms.IWin32Window that will own the modal form dialog box.</param>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <param name="caption">The text to display in the title bar of the MessageBox</param>
			/// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			/// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			/// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			/// <param name="options">One of the System.Windows.Forms.MessageBoxOptions that describes which display and association options to use for the MessageBox.  You may pass 0 if you wish to use the defaults.</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(IWin32Window ^owner, String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon, MessageBoxDefaultButton ^defaultButton, MessageBoxOptions ^options) sealed;

			//// 15
			///// <summary>
			///// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			///// </summary>
			///// <param name="owner">An implementation of the System.Windows.Forms.IWin32Window that will own the modal form dialog box.</param>
			///// <param name="text">The text to display in the MessageBox</param>
			///// <param name="caption">The text to display in the title bar of the MessageBox</param>
			///// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			///// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			///// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			///// <param name="options">One of the System.Windows.Forms.MessageBoxOptions that describes which display and association options to use for the MessageBox.  You may pass 0 if you wish to use the defaults.</param>
			///// <param name="helpFilePath">The path name of the help file to display when the user clicks the help button</param>
			///// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			//public DialogResult LogMessageBox(IWin32Window owner, string text, string caption, MessageBoxButtons buttons, MessageBoxIcon icon, MessageBoxDefaultButton defaultButton, MessageBoxOptions options, string helpFilePath)
			//{
			//    DialogResult res = MessageBox.Show(owner, text, caption, buttons, icon, defaultButton, options, helpFilePath);
			//    LogMessage(text, res);
			//    return res;
			//}

			//// 18
			///// <summary>
			///// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			///// </summary>
			///// <param name="owner">An implementation of the System.Windows.Forms.IWin32Window that will own the modal form dialog box.</param>
			///// <param name="text">The text to display in the MessageBox</param>
			///// <param name="caption">The text to display in the title bar of the MessageBox</param>
			///// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			///// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			///// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			///// <param name="options">One of the System.Windows.Forms.MessageBoxOptions that describes which display and association options to use for the MessageBox.  You may pass 0 if you wish to use the defaults.</param>
			///// <param name="helpFilePath">The path name of the help file to display when the user clicks the help button</param>
			///// <param name="navigator">One of the System.Windows.Forms.HelpNavigator values</param>
			///// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			//public DialogResult LogMessageBox(IWin32Window owner, string text, string caption, MessageBoxButtons buttons, MessageBoxIcon icon, MessageBoxDefaultButton defaultButton, MessageBoxOptions options, string helpFilePath, HelpNavigator navigator)
			//{
			//    DialogResult res = MessageBox.Show(owner, text, caption, buttons, icon, defaultButton, options, helpFilePath, navigator);
			//    LogMessage(text, res);
			//    return res;
			//}

			//// 19
			///// <summary>
			///// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			///// </summary>
			///// <param name="owner">An implementation of the System.Windows.Forms.IWin32Window that will own the modal form dialog box.</param>
			///// <param name="text">The text to display in the MessageBox</param>
			///// <param name="caption">The text to display in the title bar of the MessageBox</param>
			///// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			///// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			///// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			///// <param name="options">One of the System.Windows.Forms.MessageBoxOptions that describes which display and association options to use for the MessageBox.  You may pass 0 if you wish to use the defaults.</param>
			///// <param name="helpFilePath">The path name of the help file to display when the user clicks the help button</param>
			///// <param name="navigator">One of the System.Windows.Forms.HelpNavigator values</param>
			///// <param name="keyword">The help keyword to display when the user clicks the help button</param>
			///// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			//public DialogResult LogMessageBox(IWin32Window owner, string text, string caption, MessageBoxButtons buttons, MessageBoxIcon icon, MessageBoxDefaultButton defaultButton, MessageBoxOptions options, string helpFilePath, HelpNavigator navigator, string keyword)
			//{
			//    DialogResult res = MessageBox.Show(owner, text, caption, buttons, icon, defaultButton, options, helpFilePath, navigator, keyword);
			//    LogMessage(text, res);
			//    return res;
			//}

			//// 21
			///// <summary>
			///// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			///// </summary>
			///// <param name="owner">An implementation of the System.Windows.Forms.IWin32Window that will own the modal form dialog box.</param>
			///// <param name="text">The text to display in the MessageBox</param>
			///// <param name="caption">The text to display in the title bar of the MessageBox</param>
			///// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			///// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			///// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			///// <param name="options">One of the System.Windows.Forms.MessageBoxOptions that describes which display and association options to use for the MessageBox.  You may pass 0 if you wish to use the defaults.</param>
			///// <param name="helpFilePath">The path name of the help file to display when the user clicks the help button</param>
			///// <param name="navigator">One of the System.Windows.Forms.HelpNavigator values</param>
			///// <param name="param">The numeric ID of the help object to display when the user clicks the help button</param>
			///// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			//public DialogResult LogMessageBox(IWin32Window owner, string text, string caption, MessageBoxButtons buttons, MessageBoxIcon icon, MessageBoxDefaultButton defaultButton, MessageBoxOptions options, string helpFilePath, HelpNavigator navigator, object param)
			//{
			//    DialogResult res = MessageBox.Show(owner, text, caption, buttons, icon, defaultButton, options, helpFilePath, navigator, param);
			//    LogMessage(text, res);
			//    return res;
			//}






			#pragma endregion

			#pragma region Without Owner

			// 1
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(String ^text) sealed;

			//3
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <param name="caption">The text to display in the title bar of the MessageBox</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(String ^text, String ^caption) sealed;

			// 5
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <param name="caption">The text to display in the title bar of the MessageBox</param>
			/// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(String ^text, String ^caption, MessageBoxButtons ^buttons) sealed;

			// 7
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <param name="caption">The text to display in the title bar of the MessageBox</param>
			/// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			/// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon) sealed;

			// 9
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <param name="caption">The text to display in the title bar of the MessageBox</param>
			/// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			/// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			/// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon, MessageBoxDefaultButton ^defaultButton) sealed;

			// ll
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <param name="caption">The text to display in the title bar of the MessageBox</param>
			/// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			/// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			/// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			/// <param name="options">One of the System.Windows.Forms.MessageBoxOptions that describes which display and association options to use for the MessageBox.  You may pass 0 if you wish to use the defaults.</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon, MessageBoxDefaultButton ^defaultButton, MessageBoxOptions ^options) sealed;

			// 13
			/// <summary>
			/// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			/// </summary>
			/// <param name="text">The text to display in the MessageBox</param>
			/// <param name="caption">The text to display in the title bar of the MessageBox</param>
			/// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			/// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			/// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			/// <param name="options">One of the System.Windows.Forms.MessageBoxOptions that describes which display and association options to use for the MessageBox.  You may pass 0 if you wish to use the defaults.</param>
			/// <param name="displayHelpButton">A boolean indicating whether or not to display a help button on the messagebox</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			virtual DialogResult ^LogMessageBox(String ^text, String ^caption, MessageBoxButtons ^buttons, MessageBoxIcon ^icon, MessageBoxDefaultButton ^defaultButton, MessageBoxOptions ^options, bool displayHelpButton) sealed;

			//// 14
			///// <summary>
			///// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			///// </summary>
			///// <param name="text">The text to display in the MessageBox</param>
			///// <param name="caption">The text to display in the title bar of the MessageBox</param>
			///// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			///// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			///// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			///// <param name="options">One of the System.Windows.Forms.MessageBoxOptions that describes which display and association options to use for the MessageBox.  You may pass 0 if you wish to use the defaults.</param>
			///// <param name="helpFilePath">The path name of the help file to display when the user clicks the help button</param>
			///// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			//public DialogResult LogMessageBox(string text, string caption, MessageBoxButtons buttons, MessageBoxIcon icon, MessageBoxDefaultButton defaultButton, MessageBoxOptions options, string helpFilePath)
			//{
			//    DialogResult res = MessageBox.Show(text, caption, buttons, icon, defaultButton, options, helpFilePath);
			//    LogMessage(text, res);
			//    return res;
			//}

			//// 16
			///// <summary>
			///// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			///// </summary>
			///// <param name="text">The text to display in the MessageBox</param>
			///// <param name="caption">The text to display in the title bar of the MessageBox</param>
			///// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			///// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			///// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			///// <param name="options">One of the System.Windows.Forms.MessageBoxOptions that describes which display and association options to use for the MessageBox.  You may pass 0 if you wish to use the defaults.</param>
			///// <param name="helpFilePath">The path name of the help file to display when the user clicks the help button</param>
			///// <param name="navigator">One of the System.Windows.Forms.HelpNavigator values</param>
			///// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			//public DialogResult LogMessageBox(string text, string caption, MessageBoxButtons buttons, MessageBoxIcon icon, MessageBoxDefaultButton defaultButton, MessageBoxOptions options, string helpFilePath, HelpNavigator navigator)
			//{
			//    DialogResult res = MessageBox.Show(text, caption, buttons, icon, defaultButton, options, helpFilePath, navigator);
			//    LogMessage(text, res);
			//    return res;
			//}

			//// 17
			///// <summary>
			///// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			///// </summary>
			///// <param name="text">The text to display in the MessageBox</param>
			///// <param name="caption">The text to display in the title bar of the MessageBox</param>
			///// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			///// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			///// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			///// <param name="options">One of the System.Windows.Forms.MessageBoxOptions that describes which display and association options to use for the MessageBox.  You may pass 0 if you wish to use the defaults.</param>
			///// <param name="helpFilePath">The path name of the help file to display when the user clicks the help button</param>
			///// <param name="navigator">One of the System.Windows.Forms.HelpNavigator values</param>
			///// <param name="keyword">The help keyword to display when the user clicks the help button</param>
			///// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			//public DialogResult LogMessageBox(string text, string caption, MessageBoxButtons buttons, MessageBoxIcon icon, MessageBoxDefaultButton defaultButton, MessageBoxOptions options, string helpFilePath, HelpNavigator navigator, string keyword)
			//{
			//    DialogResult res = MessageBox.Show(text, caption, buttons, icon, defaultButton, options, helpFilePath, navigator, keyword);
			//    LogMessage(text, res);
			//    return res;
			//}

			//// 20
			///// <summary>
			///// Shows a MessageBox, logs the text of the text and the result chosen by the user.
			///// </summary>
			///// <param name="text">The text to display in the MessageBox</param>
			///// <param name="caption">The text to display in the title bar of the MessageBox</param>
			///// <param name="buttons">One of the System.Windows.Forms.MessageBoxButtons that describes which button to display in the MessageBox</param>
			///// <param name="icon">One of the System.Windows.Forms.MessageBoxIcons that describes which icon to display in the MessageBox</param>
			///// <param name="defaultButton">One of the System.Windows.Forms.MessageBoxDefaultButtons that describes the default button for the MessageBox</param>
			///// <param name="options">One of the System.Windows.Forms.MessageBoxOptions that describes which display and association options to use for the MessageBox.  You may pass 0 if you wish to use the defaults.</param>
			///// <param name="helpFilePath">The path name of the help file to display when the user clicks the help button</param>
			///// <param name="navigator">One of the System.Windows.Forms.HelpNavigator values</param>
			///// <param name="param">The numeric ID of the help object to display when the user clicks the help button</param>
			///// <returns>A System.Windows.Forms.DialogResult showing the user input from this messagebox.</returns>
			//public DialogResult LogMessageBox(string text, string caption, MessageBoxButtons buttons, MessageBoxIcon icon, MessageBoxDefaultButton defaultButton, MessageBoxOptions options, string helpFilePath, HelpNavigator navigator,  object param)
			//{
			//    DialogResult res = MessageBox.Show(text, caption, buttons, icon, defaultButton, options, helpFilePath, navigator, param);
			//    LogMessage(text, res);
			//    return res;
			//}



















			#pragma endregion

			#pragma endregion

			#pragma region InputBox Overloads

			/// <summary>
			/// Displays an InputBox form given the specified text string.  The result is returned byref.
			/// A DialogResult is returned to show whether the user cancelled the form without providing input.
			/// </summary>
			/// <param name="text">The string text to use as an input prompt.</param>
			/// <param name="result">The string result that was typed into the dialog.</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the outcome.</returns>
			virtual DialogResult ^LogInputBox(String ^text, [System::Runtime::InteropServices::Out] String ^%result) sealed;

			/// <summary>
			/// Displays an InputBox form given the specified text string.  The result is returned byref.
			/// A DialogResult is returned to show whether the user cancelled the form without providing input.
			/// </summary>
			/// <param name="text">The string text to use as an input prompt.</param>
			/// <param name="caption">The string to use in the title bar of the InputBox.</param>
			/// <param name="result">The string result that was typed into the dialog.</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the outcome.</returns>
			virtual DialogResult ^LogInputBox(String ^text, String ^caption, [System::Runtime::InteropServices::Out] String ^%result) sealed;

			/// <summary>
			/// Displays an InputBox form given the specified text string.  The result is returned byref.
			/// A DialogResult is returned to show whether the user cancelled the form without providing input.
			/// </summary>
			/// <param name="text">The string text to use as an input prompt.</param>
			/// <param name="result">The string result that was typed into the dialog.</param>
			/// <param name="caption">The string to use in the title bar of the InputBox.</param>
			/// <param name="validation">A TopoGraphicxGIS.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the outcome.</returns>
			virtual DialogResult ^LogInputBox(String ^text, String ^caption, ValidationTypes ^validation, [System::Runtime::InteropServices::Out] String ^%result) sealed;

			/// <summary>
			/// Displays an InputBox form given the specified text string.  The result is returned byref.
			/// A DialogResult is returned to show whether the user cancelled the form without providing input.
			/// </summary>
			/// <param name="text">The string text to use as an input prompt.</param>
			/// <param name="result">The string result that was typed into the dialog.</param>
			/// <param name="caption">The string to use in the title bar of the InputBox.</param>
			/// <param name="validation">A TopoGraphicxGIS.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			/// <param name="icon">Specifies an icon to display on this form.</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the outcome.</returns>
			virtual DialogResult ^LogInputBox(String ^text, String ^caption, ValidationTypes ^validation, Icon ^icon, [System::Runtime::InteropServices::Out] String ^%result) sealed;

			/// <summary>
			/// Displays an InputBox form given the specified text string.  The result is returned byref.
			/// A DialogResult is returned to show whether the user cancelled the form without providing input.
			/// </summary>
			/// <param name="owner">The window that owns this modal dialog.</param>
			/// <param name="text">The string text to use as an input prompt.</param>
			/// <param name="result">The string result that was typed into the dialog.</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the outcome.</returns>
			virtual DialogResult ^LogInputBox(Form ^owner, String ^text, [System::Runtime::InteropServices::Out] String ^%result) sealed;

			/// <summary>
			/// Displays an InputBox form given the specified text string.  The result is returned byref.
			/// A DialogResult is returned to show whether the user cancelled the form without providing input.
			/// </summary>
			/// <param name="owner">The window that owns this modal dialog.</param>
			/// <param name="text">The string text to use as an input prompt.</param>
			/// <param name="caption">The string to use in the title bar of the InputBox.</param>
			/// <param name="result">The string result that was typed into the dialog.</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the outcome.</returns>
			virtual DialogResult ^LogInputBox(Form ^owner, String ^text, String ^caption, [System::Runtime::InteropServices::Out] String ^%result) sealed;

			/// <summary>
			/// Displays an InputBox form given the specified text string.  The result is returned byref.
			/// A DialogResult is returned to show whether the user cancelled the form without providing input.
			/// </summary>
			/// <param name="owner">The window that owns this modal dialog.</param>
			/// <param name="text">The string text to use as an input prompt.</param>
			/// <param name="caption">The string to use in the title bar of the InputBox.</param>
			/// <param name="validation">A TopoGraphicxGIS.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			/// <param name="result">The string result that was typed into the dialog.</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the outcome.</returns>
			virtual DialogResult ^LogInputBox(Form ^owner, String ^text, String ^caption, ValidationTypes ^validation, [System::Runtime::InteropServices::Out] String ^%result) sealed;

			/// <summary>
			/// Displays an InputBox form given the specified text string.  The result is returned byref.
			/// A DialogResult is returned to show whether the user cancelled the form without providing input.
			/// </summary>
			/// <param name="owner">The window that owns this modal dialog.</param>
			/// <param name="text">The string text to use as an input prompt.</param>
			/// <param name="caption">The string to use in the title bar of the InputBox.</param>
			/// <param name="validation">A TopoGraphicxGIS.Main.ValidationType enumeration specifying acceptable validation to return OK.</param>
			/// <param name="icon">Specifies an icon to display on this form.</param>
			/// <param name="result">The string result that was typed into the dialog.</param>
			/// <returns>A System.Windows.Forms.DialogResult showing the outcome.</returns>
			virtual DialogResult ^LogInputBox(Form ^owner, String ^text, String ^caption, ValidationTypes ^validation, Icon ^icon, [System::Runtime::InteropServices::Out] String ^%result) sealed;



			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the list of string directories that may contain dlls with ILogManagers
			/// </summary>
			property List<String^> ^Directories
			{
				List<String^> ^get();
				void set(List<String^> ^value);
			}

			#pragma endregion




			#pragma region Component Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region IProgressHandler Members



			#pragma endregion
		};
	}
}
