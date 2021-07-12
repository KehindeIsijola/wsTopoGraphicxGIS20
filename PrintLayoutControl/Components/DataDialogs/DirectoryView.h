#pragma once

#include "../ScrollingControl.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class DirectoryItem; } }
namespace TopoGraphicxGIS { namespace Components { ref class SelectEventArgs; } }
namespace TopoGraphicxGIS { namespace Components { ref class NavigateEventArgs; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/12/2008 1:58:22 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::IO;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// DirectoryView
		/// </summary>
		public ref class DirectoryView : ScrollingControl
		{
			#pragma region Private Variables

			/// <summary>
			/// Designer variable
			/// </summary>
			//private System.ComponentModel.IContainer components; // the members to be contained
		private:
			String ^_directory;
			List<DirectoryItem^> ^_items;
			bool _ignoreSelectChanged = false;
			DirectoryItem ^_selectedItem; // the most recently selected
			DirectoryItem ^_selectionStart;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DirectoryView
			/// </summary>
		public:
			DirectoryView();

			#pragma endregion

			#pragma region Methods



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the selected item.  In cases of a multiple select, this is the 
			/// last member added to the selection.
			/// </summary>
			property DirectoryItem ^SelectedItem
			{
				DirectoryItem ^get();
				void set(DirectoryItem ^value);
			}

			/// <summary>
			/// Gets or sets the string path that should be itemized in the view.
			/// </summary>
			property String ^Directory
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the collection of DirectoryItems to draw in this control
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property List<DirectoryItem^> ^Items
			{
				List<DirectoryItem^> ^get();
				void set(List<DirectoryItem^> ^value);
			}

			/// <summary>
			/// Draws 
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnInitialize(PaintEventArgs ^e) override;


			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Handles the situation where the mouse has been pressed down.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseDown(MouseEventArgs ^e) override;

			/// <summary>
			/// Updates the buffer in order to correctly re-draw this item, if it is on the page, and then invalidates
			/// the area where this will be drawn.
			/// </summary>
			/// <param name="item">The directory item to invalidate</param>
		public:
			void RefreshItem(DirectoryItem ^item);

			///// <summary>
			///// This handles drawing but extends the
			///// </summary>
			///// <param name="e"></param>
			//protected override void OnDraw(PaintEventArgs e)
			//{
			//    base.OnDraw(e);
			//    foreach (DirectoryItem item in _items)
			//    {
			//        item.Draw(e);
			//    }

			//}

			/// <summary>
			/// Gets or sets the Font to be used for all of the items in this view.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the Font to be used for all of the items in this view.")]
			property Font ^Font
			{
				virtual Font ^get() override;
				virtual void set(Font ^value) override;
			}





			#pragma endregion

		private:
			void InitializeComponent();

			/// <summary>
			/// Removes the existing Directory Items from the control
			/// </summary>
		public:
			virtual void Clear();

			/// <summary>
			/// Causes the control to refresh the current content.
			/// </summary>
			void UpdateContent();



		private:
			void AddFiles(int %tp, int fontHeight);

			void item_SelectChanged(Object ^sender, SelectEventArgs ^e);


			/// <summary>
			/// Systematically clears any currently selected items.
			/// </summary>
		public:
			void ClearSelection();

		private:
			void AddFolders(int %tp, int fontHeight);

			void item_Navigate(Object ^sender, NavigateEventArgs ^e);

		};
	}
}
