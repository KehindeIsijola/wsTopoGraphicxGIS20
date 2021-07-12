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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/7/2009 10:20:32 AM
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
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// A vertical scroll control adds a scroll bar in the vertical case, but never in the horizontal case.
		/// This is useful if the content should simply autosize to fit the horizontal width of the control.
		/// </summary>
		[ToolboxItem(false)]
		public ref class VerticalScrollControl : Control
		{

			#pragma region Events

			/// <summary>
			/// Occurs after the base drawing content has been rendered to the page.
			/// </summary>
		public:
			event EventHandler<PaintEventArgs^> ^Initialized;



			#pragma endregion

			#pragma region Private Variables

		private:
			VScrollBar ^scrVertical;
			Bitmap ^_buffer;
			Brush ^_backcolorBrush;
			Brush ^_controlBrush;
			Brush ^_backImageBrush;
			bool _isInitialized = false;

			Rectangle ^_controlRectangle;
			Rectangle ^_documentRectangle;
			bool _firstDrawing = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ScrollingControl
			/// </summary>
		public:
			virtual ~VerticalScrollControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!VerticalScrollControl()
			{
				this->DisposeObject(false);
			}

		public:
			VerticalScrollControl();

			#pragma endregion


		private:
			void InitializeComponent();


			void scrVertical_Scroll(Object ^sender, ScrollEventArgs ^e);






			#pragma region Methods


			/// <summary>
			/// Gets a rectangle in document coordinates for hte specified rectangle in client coordinates
			/// </summary>
			/// <param name="rect"></param>
			/// <returns></returns>
		public:
			Rectangle ^ClientToDocument(Rectangle ^rect);

			/// <summary>
			/// Translates a rectangle from document coordinates to coordinates relative to the client control
			/// </summary>
			/// <param name="rect"></param>
			/// <returns></returns>
			Rectangle ^DocumentToClient(Rectangle ^rect);



			/// <summary>
			/// Recalculates the size and visibility of the scroll bars based on the current document.
			/// </summary>
			void ResetScroll();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the background color to use for this control
			/// </summary>
			property Color ^BackColor
			{
				virtual Color ^get() override;
				virtual void set(Color ^value) override;
			}


			/// <summary>
			/// 
			/// </summary>
			property Image ^BackgroundImage
			{
				virtual Image ^get() override;
				virtual void set(Image ^value) override;
			}

			/// <summary>
			/// Gets the rectangular region of the control in page coordinates.
			/// </summary>
			property Rectangle ^ControlRectangle
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}


			/// <summary>
			/// Gets or sets the rectangle for the entire content, whether on the page buffer or not.  X and Y for this 
			/// are always 0.
			/// </summary>
			property Rectangle ^DocumentRectangle
			{
				virtual Rectangle ^get();
				virtual void set(Rectangle ^value);
			}




			/// <summary>
			/// Gets or sets whether or not the page for this control has been drawn.
			/// </summary>
			property bool IsInitialized
			{
				bool get();
				void set(bool value);
			}


			///// <summary>
			///// Gets or sets the page image being used as a buffer.  This is useful
			///// for content changes that need to be made rapidly.  First refresh
			///// a small region of this page, and then invalidate the client rectangle.
			///// </summary>
			//[DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
			//public Bitmap Page
			//{
			//    get { return _page; }
			//    set { _page = value; }
			//}

			///// <summary>
			///// A page is the buffered scrollable content.  Content off the page
			///// must be drawn to the page before it can be displayed in the client.
			///// The Page Rectangle is in document coordinates.
			///// </summary>
			//[DesignerSerializationVisibility(DesignerSerializationVisibility.Hidden)]
			//public Rectangle PageRectangle
			//{
			//    get { return _pageRectangle; }
			//    set { _pageRectangle = value; }
			//}

			/// <summary>
			/// Gets or sets a boolean indicating whether the vertical scroll should be permitted
			/// </summary>
			property bool VerticalScrollEnabled
			{
				bool get();
				void set(bool value);
			}


			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Prevent flicker by preventing this
			/// </summary>
			/// <param name="pevent"></param>
		protected:
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

			/// <summary>
			/// On Paint only paints the specified clip rectangle, but paints
			/// it from the page buffer.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaint(PaintEventArgs ^e) override;

			/// <summary>
			/// Occurs during custom drawing when erasing things
			/// </summary>
			/// <param name="e"></param>
			virtual void OnDrawBackground(PaintEventArgs ^e);

			/// <summary>
			/// Occurs during custom drawing
			/// </summary>
			/// <param name="e"></param>
			virtual void OnDraw(PaintEventArgs ^e);

			/// <summary>
			/// Disposes the unmanaged memory objects and optionally disposes
			/// the managed memory objects
			/// </summary>
			/// <param name="disposing"></param>
		private:
			void DisposeObject(bool disposing);


			/// <summary>
			/// Fires the Initialized event
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnInitialize(PaintEventArgs ^e);



			/// <summary>
			/// 
			/// </summary>
			/// <param name="e"></param>
			virtual void OnResize(EventArgs ^e) override;

			#pragma endregion


			#pragma region Private Methods

			// Redraws the entire contents of the page.
		private:
			void Initialize();



			#pragma endregion
		};
	}
}
