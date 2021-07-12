#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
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
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in February 2008
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Main
	{
		/// <summary>
		/// A set of PaintEventArgs that can be used before a drawing function in order to cancel an event.
		/// </summary>
		public ref class MessageCancel : System::EventArgs
		{

		private:
			bool _cancel = false; // decides to cancel something
			String ^_message; // a message of what is happening.

			/// <summary>
			/// Creates a new instance of the MessageCancel Event Arguments
			/// </summary>
			/// <param name="message">A string message to convey with this event.</param>
		public:
			MessageCancel(String ^message);

			/// <summary>
			/// Returns a boolean specifying whether the action that caused this event should be canceled.
			/// </summary>
			property bool Cancel
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// The message allowing someone to decide whether or not the process should be cancelled.  For instance,
			/// when writing a new file, a message might show "The file C:\bob.txt already exists, overwrite it?"
			/// </summary>
			property String ^Message
			{
				virtual String ^get();
			protected:
				virtual void set(String ^value);

			}



		};
	}
}
