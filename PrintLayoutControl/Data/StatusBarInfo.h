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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/15/2009 4:56:48 PM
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

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// StatusBarInfo
		/// </summary>
		public ref class StatusBarInfo
		{
			#pragma region Private Variables

		private:
			bool _getFromProjection = false;
			String ^_alternate;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of StatusBarInfo
			/// </summary>
		public:
			StatusBarInfo();

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the alternate string to show in the event that GetFromProjection is false.
			/// </summary>
			property String ^Alternate
			{
				String ^get();
				void set(String ^value);
			}


			/// <summary>
			/// Gets or sets a boolean indicating whether or not status bar coordinates should display the unites derived from the projection string.
			/// </summary>
			property bool GetFromProjection
			{
				bool get();
				void set(bool value);
			}


			#pragma endregion



		};
	}
}
