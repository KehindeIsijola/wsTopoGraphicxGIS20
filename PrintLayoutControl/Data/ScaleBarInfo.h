#pragma once

#include "ScaleBarPositions.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/15/2009 4:32:44 PM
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
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// ScaleBarInfo
		/// </summary>
		public ref class ScaleBarInfo
		{
			#pragma region Private Variables

		private:
			bool _visible = false;
			ScaleBarPositions _position = safe_cast<ScaleBarPositions>(0);
			String ^_unit;
			Color _foreColor;
			Color _backColor;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ScaleBarInfo
			/// </summary>
		public:
			ScaleBarInfo();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the backcolor
			/// </summary>
			property Color BackColor
			{
				Color get();
				void set(Color value);
			}

			/// <summary>
			/// Gets or sets the forecolor
			/// </summary>
			property Color ForeColor
			{
				Color get();
				void set(Color value);
			}

			/// <summary>
			/// Gets or sets what position that the scalebar should load in
			/// </summary>
			property ScaleBarPositions Position
			{
				ScaleBarPositions get();
				void set(ScaleBarPositions value);
			}

			/// <summary>
			/// Gets or sets the unit for the scalebar.
			/// </summary>
			property String ^Unit
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets whether to show the scale bar.
			/// </summary>
			property bool Visible
			{
				bool get();
				void set(bool value);
			}

			#pragma endregion



		};
	}
}
