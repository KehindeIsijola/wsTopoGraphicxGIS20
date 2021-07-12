#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Layout { ref class LayoutControl; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout.LayoutListBox
// Description:  Shows a list of all the items in the layout control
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/28/2009 4:23:05 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
//using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::Drawing::Drawing2D;
//using namespace TopoGraphicxGIS::Layout::Elements;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		/// <summary>
		/// This is designed to automatically have add, subtract, up and down arrows for working with a simple collection of items.
		/// </summary>
		public ref class LayoutListBox : UserControl
		{

			#pragma region ---------------- Class Variables

			//Internal Variables
		private:
			ListBox ^_lbxItems;
			Panel ^_btnPanel;
			Button ^_btnDown;
			Button ^_btnUp;
			Button ^_btnRemove;
			Panel ^_listPanel;
			TopoGraphicxGIS::Layout::LayoutControl ^_layoutControl;
			bool _suppressSelectionChange = false;

			// Required designer variable.
			System::ComponentModel::IContainer ^components = nullptr;

			#pragma endregion

			#pragma region ---------------- Properties

			/// <summary>
			/// Gets or sets the layoutControl
			/// </summary>
		public:
			virtual ~LayoutListBox()
			{
				this->DisposeObject(true);
			}

		private protected:
			!LayoutListBox()
			{
				this->DisposeObject(false);
			}

		public:
			[Browsable(false)]
			property TopoGraphicxGIS::Layout::LayoutControl ^LayoutControl
			{
				TopoGraphicxGIS::Layout::LayoutControl ^get();
				void set(TopoGraphicxGIS::Layout::LayoutControl ^value);
			}

			#pragma endregion

			#pragma region ---------------- Constructors

			/// <summary>
			/// Creates a new instance of the Collection Control
			/// </summary>
			LayoutListBox();

			#pragma endregion

			#pragma region ---------------- Drawing Code

		private:
			void lbxItems_DrawItem(Object ^sender, DrawItemEventArgs ^e);

			#pragma endregion

			#pragma region ---------------- Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			#pragma endregion

			#pragma region ---------------- Public Methods

			/// <summary>
			/// Refreshes the items in the list to accuratly reflect the current collection
			/// </summary>
		public:
			void RefreshList();

			#pragma endregion

			#pragma region ---------------- Event Handlers

		private:
			void le_ThumbnailChanged(Object ^sender, EventArgs ^e);

			void _layoutControl_ElementsChanged(Object ^sender, EventArgs ^e);

			void _layoutControl_SelectionChanged(Object ^sender, EventArgs ^e);

			void lbxItems_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void btnDown_Click(Object ^sender, EventArgs ^e);

			void btnUp_Click(Object ^sender, EventArgs ^e);

			void btnRemove_Click(Object ^sender, EventArgs ^e);

			void LayoutListBox_KeyUp(Object ^sender, KeyEventArgs ^e);

			#pragma endregion

			#pragma region ---------------- Protected Methods

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			#pragma endregion

		};
	}
}
