#pragma once

using namespace System;

#include "LegendItem.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/9/2008 6:52:58 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::ComponentModel;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// LegendIcon
		/// </summary>
		[ToolboxItem(false)]
		public ref class LegendIcon : LegendItem
		{


			#pragma region Private Variables

		private:
			Icon ^_icon;

			#pragma endregion


			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LegendIcon
			/// </summary>
		public:
			LegendIcon();
		private:
			void Configure();

			#pragma endregion

			#pragma region Methods

		public:
			virtual Size ^GetLegendSymbolSize() override;

			/// <summary>
			/// Draws the icon to the legend
			/// </summary>
			/// <param name="g"></param>
			/// <param name="box"></param>
			virtual void LegendSymbol_Painted(Graphics ^g, Rectangle ^box) override;

			#pragma endregion



			#pragma region Properties




			/// <summary>
			/// The icon to draw for this legend item
			/// </summary>
			property Icon ^Icon
			{
				virtual Icon ^get();
				virtual void set(Icon ^value);
			}



			#pragma endregion

		};
	}
}
