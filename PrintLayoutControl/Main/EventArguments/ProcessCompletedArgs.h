#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/26/2008 10:18:21 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// This is partly for logging, but also partly for asynchronous processes.
		/// </summary>
		public ref class ProcessCompletedArgs : AsyncCompletedEventArgs
		{
			#pragma region Private Variables

		private:
			String ^_name;
			DateTime _time;
			Object ^_result;
			bool _resultIsValid = false;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ProcessEndedArgs
			/// </summary>
			/// <param name="userState">A unique identifier for this process</param>
		protected:
			ProcessCompletedArgs(Object ^userState);

			/// <summary>
			/// Creates a ProcessCompletedArgs for the specified process name.
			/// </summary>
			/// <param name="userState">A unique identifier for this process</param>
			/// <param name="name">The name of the process that is ending.</param>
		public:
			ProcessCompletedArgs(Object ^userState, String ^name);

			/// <summary>
			/// Creates a ProcessCompletedArgs for the specific process name
			/// </summary>
			/// <param name="userState">A unique identifier for this process</param>
			/// <param name="name">The name of the process which is completed</param>
			/// <param name="cancelled">Boolean, true if the process was cancelled.</param>
			ProcessCompletedArgs(Object ^userState, String ^name, bool cancelled);

			/// <summary>
			/// Creates a ProcessCompletedArgs for process name.  In this case, it assumes
			/// that there was no exception was thrown, and the process was not cancelled.
			/// </summary>
			/// <param name="userState">A unique identifier for this process</param>
			/// <param name="name">The name of the process which is completed</param>
			/// <param name="result">The result, if any, that was created by the process</param>
			ProcessCompletedArgs(Object ^userState, String ^name, Object ^result);

			/// <summary>
			/// Creates a ProcessCompletedArgs where this process threw an exception.
			/// </summary>
			/// <param name="userState">A unique identifier for this process</param>
			/// <param name="name">The string name of the process.</param>
			/// <param name="error">The exception that caused the termination of the process.</param>
			ProcessCompletedArgs(Object ^userState, String ^name, Exception ^error);




			#pragma endregion



			#pragma region Properties


			/// <summary>
			/// Gets the name of the process that was completed
			/// </summary>
			property String ^Name
			{
				virtual String ^get();
			protected:
				virtual void set(String ^value);
			}

			/// <summary>
			/// Gets the object result from the process, if any.  Attempting to access
			/// this after an exception or cancellation will throw an InvalidOperationException
			/// </summary>
			property Object ^Result
			{
				Object ^get();
			protected:
				void set(Object ^value);
			}

			/// <summary>
			/// Gets a boolean indicating whether the process completed corrected and was not
			/// cancelled and did not throw an error.  
			/// </summary>
			property bool ResultIsValid
			{
				bool get();
			protected:
				void set(bool value);
			}


			/// <summary>
			/// Gets the time when this event occured
			/// </summary>
			property DateTime Time
			{
				virtual DateTime get();
			protected:
				virtual void set(DateTime value);
			}






			#pragma endregion



		};
	}
}
