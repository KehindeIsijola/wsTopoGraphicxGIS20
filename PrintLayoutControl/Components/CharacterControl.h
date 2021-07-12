#pragma once

#include "VerticalScrollControl.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/3/2009 10:46:05 AM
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
using namespace System::ComponentModel;
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// CharacterControl
		/// </summary>
		[DefaultEvent("PopupClicked")]
		public ref class CharacterControl : VerticalScrollControl
		{
			#pragma region Public Events

			/// <summary>
			/// Occurs when a magnification box is clicked
			/// </summary>
		public:
			event EventHandler ^PopupClicked;

			#pragma endregion

			#pragma region Private Variables


		private:
			Byte _typeSet = 0;
			Size ^_cellSize;
			Byte _selectedChar = 0;
			bool _isSelected = false;
			int _numColumns = 0;
			bool _isPopup = false;
			bool _dynamicColumns = false;
			Color ^_selectionBackColor;
			Color ^_selectionForeColor;
			IWindowsFormsEditorService ^_editorService;
			ICharacterSymbol ^_symbol;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CharacterControl
			/// </summary>
		public:
			CharacterControl();

			/// <summary>
			/// Creates a new instance of a CharacterControl designed to edit the specific symbol
			/// </summary>
			/// <param name="editorService"></param>
			/// <param name="symbol"></param>
			CharacterControl(IWindowsFormsEditorService ^editorService, ICharacterSymbol ^symbol);

		private:
			void Configure();

			#pragma endregion

			#pragma region Methods



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the cell size.
			/// </summary>
		public:
			property Size ^CellSize
			{
				Size ^get();
				void set(Size ^value);
			}

			/// <summary>
			/// Overrides underlying behavior to hide it in the properties list for this control from serialization
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Rectangle ^DocumentRectangle
			{
				virtual Rectangle ^get() override;
				virtual void set(Rectangle ^value) override;
			}

			/// <summary>
			/// Gets or sets a boolean that, if true, indicates that this form should restructure the columns
			/// as it is resized so that all the columns are visible.
			/// </summary>
			property bool DynamicColumns
			{
				bool get();
				void set(bool value);
			}



			/// <summary>
			/// Gets or sets whether or not this item is selected
			/// </summary>
			property bool IsSelected
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the number of columns
			/// </summary>
			property int NumColumns
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets the number of rows, which is controlled by having to show 256 cells
			/// in the given number of columns.
			/// </summary>
			property int NumRows
			{
				int get();
			}

			/// <summary>
			/// Gets or sets the background color for the selection
			/// </summary>
			property Color ^SelectionBackColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// The Font Color for the selection
			/// </summary>
			property Color ^SelectionForeColor
			{
				Color ^get();
				void set(Color ^value);
			}



			/// <summary>
			/// Gets or sets the byte that describes the "larger" of the two bytes for a unicode set.
			/// The 256 character slots illustrate the sub-categories for those elements.
			/// </summary>
			property Byte TypeSet
			{
				Byte get();
				void set(Byte value);
			}

			/// <summary>
			/// Gets or sets the selected character
			/// </summary>
			property Byte SelectedChar
			{
				Byte get();
				void set(Byte value);
			}

			/// <summary>
			/// Gets the string form of the selected character
			/// </summary>
			property String ^SelectedString
			{
				String ^get();
			}


			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Handles the situation where a mouse up should show a magnified version of the character.
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseUp(System::Windows::Forms::MouseEventArgs ^e) override;

			/// <summary>
			/// Fires the PopupClicked event args, and closes a drop down editor if it exists.
			/// </summary>
			virtual void OnPopupClicked();





			/// <summary>
			/// 
			/// </summary>
			/// <param name="e"></param>
			virtual void OnInitialize(System::Windows::Forms::PaintEventArgs ^e) override;

			/// <summary>
			/// Occurs whenever this control is resized, and forces invalidation of the entire control because
			/// we are completely changing how the paging works.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnResize(EventArgs ^e) override;


			#pragma endregion

			#pragma region Private Methods

		private:
			Rectangle ^GetPopupRectangle();

			Rectangle ^GetSelectedRectangle();


			#pragma endregion
		};
	}
}
