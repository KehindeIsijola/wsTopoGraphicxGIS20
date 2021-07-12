#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/21/2009 4:10:28 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// This control doesn't actually pre-load items, it merely overrides how the items
		/// are drawn.
		/// </summary>
		private ref class FontFamilyDropDown : ComboBox
		{
			#pragma region Private Variables


			#pragma endregion

			#pragma region Constructors



			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// Occurs during the drawing of an item
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnDrawItem(DrawItemEventArgs ^e) override;


			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
