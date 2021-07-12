#pragma once

#include "ItemTypes.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/12/2008 2:06:42 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace System::IO;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// DirectoryItems can be either Files or Folders
		/// </summary>
		public ref class DirectoryItem
		{

			#pragma region Events



			#pragma endregion



			#pragma region Private Variables

		private:
			Image ^_customImage;
			ItemTypes _itemType = safe_cast<ItemTypes>(0);
			bool _showImage = false;
			Color ^_fontColor;
			bool _isHighlighted = false;
			bool _isSelected = false;
			Timer ^_highlightTimer;
			String ^_path;
			bool _isOutlined = false;
			Rectangle ^_box;
			Font ^_font;
			String ^_text;
			Color ^_backColor;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DirectoryItem
			/// </summary>
		public:
			DirectoryItem();

			/// <summary>
			/// Creates a new instance of a directory item based on the specified path.
			/// </summary>
			/// <param name="path"></param>
			DirectoryItem(String ^path);

		private:
			void Configure(String ^path);

			//void _highlightTimer_Tick(object sender, EventArgs e)
			//{
			//    Point mouse = this.PointToClient(Cursor.Position);
			//    if (ClientRectangle.Contains(mouse)) return;
			//    _highlightTimer.Stop();
			//    IsHighlighted = false;
			//}

			#pragma endregion

			#pragma region Methods



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the background color for this item.
			/// </summary>
		public:
			property Color ^BackColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the rectangle in 
			/// </summary>
			property Rectangle ^Bounds
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// Gets a rectangle in control coordinates showing the size of this control
			/// </summary>
			property Rectangle ^ClientRectangle
			{
				Rectangle ^get();
			}

			/// <summary>
			/// Gets or sets the custom icon that is used if the ItemType is set to custom
			/// </summary>
			property Image ^CustomImage
			{
				Image ^get();
				void set(Image ^value);
			}

			/// <summary>
			/// Gets or sets the font for this directory item
			/// </summary>
			property Font ^Font
			{
				Font ^get();
				void set(Font ^value);
			}

			/// <summary>
			/// Gets or sets the color that should be used for drawing the fonts.
			/// </summary>
			property Color ^FontColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets the icon that should be used
			/// </summary>
			property Image ^Image
			{
				virtual Image ^get();
			}

			/// <summary>
			/// Gets or sets whether this specific item should be drawn highlighted
			/// </summary>
			property bool IsHighlighted
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean that controls whether or not a black dotted rectangle
			/// will surround this item.
			/// </summary>
			property bool IsOutlined
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets whether this specific item should be drawn highlighted
			/// </summary>
			property bool IsSelected
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or set the ItemType for this particular directory item.
			/// </summary>
			property ItemTypes ItemType
			{
				ItemTypes get();
				void set(ItemTypes value);
			}



			/// <summary>
			/// Gets or sets the complete path for this directory item.
			/// </summary>
			property String ^Path
			{
				String ^get();
				void set(String ^value);
			}



			/// <summary>
			/// Gets or sets a boolean governing whether or not an icon should be drawn.
			/// </summary>
			property bool ShowImage
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the string text for this directory item.
			/// </summary>
			property String ^Text
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or set the integer top of this item
			/// </summary>
			property int Top
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the width of this control
			/// </summary>
			property int Width
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the height of this control
			/// </summary>
			property int Height
			{
				int get();
				void set(int value);
			}


			#pragma endregion

			#pragma region Protected Methods



			///// <summary>
			///// Fires the HighlightChanged event
			///// </summary>
			///// <param name="isHighlighted">Specifies the new boolean for whether or not this control is highlighted</param>
			//protected virtual void OnHighlightChanged(bool isHighlighted)
			//{
			//    Invalidate();
			//    if (HighlightChanged != null) HighlightChanged(this, new HighlightEventArgs(isHighlighted));
			//}

			///// <summary>
			///// Handles the OnMouseMove event to initialize the Highlight Changed method
			///// </summary>
			///// <param name="e"></param>
			//protected override void OnMouseMove(MouseEventArgs e)
			//{
			//    base.OnMouseMove(e);
			//    IsHighlighted = true;
			//}

			///// <summary>
			///// Overrides the base double click behavior to add the navigate functionality
			///// </summary>
			///// <param name="e"></param>
			//protected override void OnDoubleClick(EventArgs e)
			//{
			//    OnNavigate(_path);
			//    base.OnDoubleClick(e);
			//}

			///// <summary>
			///// Fires the Navigate event
			///// </summary>
			///// <param name="path">The string path to navigate to</param>
			//protected virtual void OnNavigate(string path)
			//{
			//    if (Navigate != null) Navigate(this, new NavigateEventArgs(path));
			//}

			/// <summary>
			/// This method instructs this item to draw itself onto the specified graphics surface.
			/// </summary>
			/// <param name="e">A PaintEventArgs that contains the Graphics object needed for drawing.</param>
			virtual void Draw(PaintEventArgs ^e);

			/// <summary>
			/// This supplies the basic drawing for this one element where the graphics object has been transformed
			/// based on the position of this item.
			/// </summary>
			/// <param name="e">A PaintEventArgs that contains the Graphics object needed for drawing.</param>
		protected:
			virtual void OnDraw(PaintEventArgs ^e);

			///// <summary>
			///// Fires the SelectedChanged event
			///// </summary>
			///// <param name="isSelected">Boolean that is true if the new state for this item is selected</param>
			//protected virtual void OnSelectChanged(bool isSelected)
			//{
			//    if(SelectChanged != null)SelectChanged(this, new SelectEventArgs(isSelected));
			//    Invalidate();
			//}




			#pragma endregion

			#pragma region Private Methods

		private:
			void DrawRoundedRectangle(Graphics ^g, Pen ^pen, Rectangle ^rect);

			#pragma endregion

		};
	}
}
