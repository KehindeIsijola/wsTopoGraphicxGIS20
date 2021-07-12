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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/12/2008 1:15:49 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::ComponentModel;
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
		/// The OpenFileElement can be added directly to a form and supports all of the
		/// basic dialog options that are important for browsing vector/raster/image
		/// data.
		/// </summary>
		private ref class OpenFileElement : UserControl
		{
		private:
			ImageList ^imlImages;
			IContainer ^components;
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of OpenFileElement
			/// </summary>
		public:
			OpenFileElement();

			#pragma endregion

		private:
			void InitializeComponent();

			#pragma region Methods

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
