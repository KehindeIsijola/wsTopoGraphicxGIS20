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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/26/2008 11:55:46 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// ProgressChangedArgs
		/// </summary>
		public ref class ProgressChangedArgs : ProgressChangedEventArgs
		{
			#pragma region Private Variables

		private:
			String ^_key;
			String ^_message;



			#pragma endregion

			#pragma region Constructors


			/// <summary>
			/// Creates a new instance of ProgressChangedArgs
			/// </summary>
			/// <param name="progressPercentage">The integer percentage of completion from 0 to 100</param>
			/// <param name="userState">An object identifying the process</param>
		public:
			ProgressChangedArgs(int progressPercentage, Object ^userState);

			/// <summary>
			/// Creates a new instance of ProgressChangedArgs
			/// </summary>
			/// <param name="progressPercentage">The integer percentage of completion from 0 to 100</param>
			/// <param name="userState">An object identifying the process</param>
			/// <param name="message">A string describing the full message that should appear.</param>
			ProgressChangedArgs(int progressPercentage, Object ^userState, String ^message);

			/// <summary>
			/// Creates a new instance of ProgressChangedArgs
			/// </summary>
			/// <param name="key">A string key that indicates how this progress event should be handled</param>
			/// <param name="progressPercentage">The integer percentage of completion from 0 to 100</param>
			/// <param name="userState">An object identifying the process</param>
			/// <param name="message">The message to display.</param>
			ProgressChangedArgs(int progressPercentage, Object ^userState, String ^message, String ^key);

			#pragma endregion

			#pragma region Methods


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// A string key that indicates how this progress event should be handled
			/// </summary>
			property String ^Key
			{
				String ^get();
			protected:
				void set(String ^value);
			}

			/// <summary>
			/// The message to display.
			/// </summary>
			property String ^Message
			{
				String ^get();
			protected:
				void set(String ^value);
			}

			#pragma endregion



		};
	}
}
