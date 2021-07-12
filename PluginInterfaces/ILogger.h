#pragma once

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{
		/// <summary>
		/// Implementing this interface will allow the plugin developer to
		/// intercept the different log levels.
		/// </summary>
		public interface class ILogger : IProgressHandler
		{
			/// <summary>
			/// The Complete exception is passed here.  To get the stack
			/// trace, be sure to call ex.ToString().
			/// </summary>
			/// <param name="ex">The exception that was thrown by TopoGraphicxGIS.</param>
			void Exception(System::Exception ^ex);

			/// <summary>
			/// This event will allow the registering of an entrance into a public Method of a "tools" related
			/// action to register its entrance into a function as well as logging the parameter names
			/// and a type specific indicator of their value.
			/// </summary>
			/// <param name="MethodName">The string name of the method</param>
			/// <param name="Parameters">The list of calling parameters</param>
			void PublicMethodEntered(String ^MethodName, List<String^> ^Parameters);

			/// <summary>
			/// This event will allow the registering of the exit from each public method
			/// </summary>
			/// <param name="MethodName">The Method name of the method being left</param>
			void PublicMethodLeft(String ^MethodName);

			/// <summary>
			/// A status message was sent.  Complex methods that have a few major steps will
			/// call a status message to show which step the process is in.  Loops will call
			/// the progress method instead.
			/// </summary>
			/// <param name="Message">The string message that was posted.</param>
			void Status(String ^Message);

			/// <summary>
			/// This method allows a user to recieve messages that were shown to the user, as well as
			/// their choice on those message boxes.
			/// </summary>
			/// <param name="MessageText">A System.Windows.Forms.MessageBox after it has resolved.</param>
			/// <param name="result">A DialogResult from showing a message</param>
			void MessageBoxShown(String ^MessageText, System::Windows::Forms::DialogResult result);


			/// <summary>
			/// This method allows the logger to recieve information about input boxes that were shown
			/// as well as the values enterred into them and the result.
			/// </summary>
			/// <param name="MessageText">The string message that appeared on the InputBox</param>
			/// <param name="result">The ystem.Windows.Forms.DialogResult describing if the value was cancelled </param>
			/// <param name="value">The string containing the value entered.</param>
			void InputBoxShown(String ^MessageText, System::Windows::Forms::DialogResult result, String ^value);

			/// <summary>
			/// Gets a string description for this logger.
			/// </summary>
			property String ^Description{String ^get();}

			/// <summary>
			/// Gets or Sets an integer key to keep track of this logger.
			/// When you add this logger to a LogManager, it will attempt to keep track of the
			/// logger by using the key it was given.  If that key is already in use, this
			/// will be set to the next available integer.
			/// </summary>
			property int Key{int get(); void set(int value);}
		};
	}
}
