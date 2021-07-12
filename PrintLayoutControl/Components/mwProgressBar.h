#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/11/2009 5:05:40 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// mwProgressBar
		/// </summary>
		public ref class mwProgressBar : ProgressBar, IProgressHandler
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of mwProgressBar
			/// </summary>
		public:
			mwProgressBar();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// This method is thread safe so that people calling this method don't cause a cross-thread violation
			/// by updating the progress indicator from a different thread
			/// </summary>
			/// <param name="key">A string message with just a description of what is happening, but no percent completion information</param>
			/// <param name="percent">The integer percent from 0 to 100</param>
			/// <param name="message">A message</param>
			void Progress(String ^key, int percent, String ^message);

		private:
			delegate void UpdateProg(String ^key, int percent, String ^message);

			void UpdateProgress(String ^key, int percent, String ^message);

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
