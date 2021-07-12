#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Layout { ref class LayoutControl; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout.LayoutPropertyGrid
// Description:  A property grid designed to work along with the layout engine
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
// The Original Code is TopoGraphicxGIS.dll Version 6.0
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Jul, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************

using namespace System;
using namespace System::Windows::Forms;
//using namespace TopoGraphicxGIS::Layout::Elements;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		/// <summary>
		/// This is a control that allows users to easilly modify the various aspects of many different layout components
		/// </summary>
		public ref class LayoutPropertyGrid : UserControl
		{
		private:
			PropertyGrid ^_propertyGrid;
			TopoGraphicxGIS::Layout::LayoutControl ^_layoutControl;

			/// <summary>
			/// Creates a new instance of the Layout Property Grid
			/// </summary>
		public:
			LayoutPropertyGrid();

			/// <summary>
			/// Gets or sets the layout control associated with this property grid
			/// </summary>
			[Browsable(false)]
			property TopoGraphicxGIS::Layout::LayoutControl ^LayoutControl
			{
				TopoGraphicxGIS::Layout::LayoutControl ^get();
				void set(TopoGraphicxGIS::Layout::LayoutControl ^value);
			}

			#pragma region ------------------- Event Handlers

			/// <summary>
			/// If the selection changes this event is called
			/// </summary>
		private:
			void LayoutControlSelectionChanged(Object ^sender, EventArgs ^e);

			void SelecteElementInvalidated(Object ^sender, EventArgs ^e);


			void LayoutPropertyGrid_KeyUp(Object ^sender, KeyEventArgs ^e);

			#pragma endregion

			#pragma region Windows Form Designer generated code

			void InitializeComponent();

			#pragma endregion
		};
	}
}
