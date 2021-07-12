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
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// This is designed to automatically have add, subtract, up and down arrows for working with a simple collection of items.
		/// </summary>
		private ref class SymbolCollectionControl : UserControl
		{
			#pragma region Events

			/// <summary>
			/// Occurs when someone clicks the add button.
			/// </summary>
		public:
			event EventHandler ^AddClicked;

			/// <summary>
			/// Occurs when someone selects one of the items in the list box
			/// </summary>
			event EventHandler ^SelectedItemChanged;

			/// <summary>
			/// Occurs when either the Promote or Demote function has been used,
			/// changing the order.
			/// </summary>
			event EventHandler ^OrderChanged;

			/// <summary>
			/// Occurs when the remove button has been clicked
			/// </summary>
			event EventHandler ^RemoveClicked;

			/// <summary>
			/// Occurs when the list has been added, removed, or re-ordered in any way.
			/// </summary>
			event EventHandler ^ListChanged;

			#pragma endregion

			#pragma region Private Variables

		private:
			ListBox ^lbxItems;
			Panel ^panel1;
			Button ^btnAdd;
			Button ^btnDown;
			Button ^btnUp;
			Button ^btnRemove;

			/// <summary> 
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;
			IList<ISymbol^> ^_symbols;
			ScaleModes ^_scaleMode;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the Collection Control
			/// </summary>
		public:
			virtual ~SymbolCollectionControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!SymbolCollectionControl()
			{
				this->DisposeObject(false);
			}

		public:
			SymbolCollectionControl();

		private:
			void lbxItems_DrawItem(Object ^sender, DrawItemEventArgs ^e);



			#pragma endregion

			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			void lbxItems_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Fires the SelectedItemChanged event
			/// </summary>
		protected:
			virtual void OnSelectedItemChanged();


			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// Refreshes the items in the list to accuratly reflect the current collection
			/// </summary>
		public:
			void RefreshList();


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the item height for this control.
			/// </summary>
			property int ItemHeight
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the scale mode.  If the scale mode is set to geographic, then the
			/// specified size will be ignored when drawing the symbolic representation.
			/// </summary>
			property ScaleModes ^ScaleMode
			{
				ScaleModes ^get();
				void set(ScaleModes ^value);
			}

			/// <summary>
			/// Gets the selected item cast as an object.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property ISymbol ^SelectedSymbol
			{
				ISymbol ^get();
				void set(ISymbol ^value);
			}

			/// <summary>
			/// Gets or sets the core list of strokes that will be drawn here.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IList<ISymbol^> ^Symbols
			{
				IList<ISymbol^> ^get();
				void set(IList<ISymbol^> ^value);
			}




			#pragma endregion


			#pragma region Event Handlers

		private:
			void btnAdd_Click(Object ^sender, EventArgs ^e);


			void btnDown_Click(Object ^sender, EventArgs ^e);


			void btnRemove_Click(Object ^sender, EventArgs ^e);

			void btnUp_Click(Object ^sender, EventArgs ^e);



			#pragma endregion


			#pragma region Protected Methods

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);


			/// <summary>
			/// Fires the AddClicked event
			/// </summary>
		protected:
			virtual void OnAdd();



			/// <summary>
			/// Fires the ListChanged event
			/// </summary>
			virtual void OnListChanged();

			/// <summary>
			/// Fires the RemoveCLicked event
			/// </summary>
			virtual void OnRemoveClick();

			/// <summary>
			/// Fires the OnOrderChanged event
			/// </summary>
			virtual void OnOrderChanged();

			#pragma endregion

		};
	}
}
