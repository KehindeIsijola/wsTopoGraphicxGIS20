#pragma once

#include "../LayoutEnums.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout
// Description:  The TopoGraphicxGIS ILayoutElement the interface used by all elements that can be added to the layout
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
using namespace System::Drawing;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{
			/// <summary>
			/// The interface for all elements that can be added to the layout control
			/// </summary>
			[Serializable]
			public ref class LayoutElement abstract
			{
				#pragma region Events

				/// <summary>
				/// Fires when the layout element is invalidated
				/// </summary>
			public:
				event EventHandler ^Invalidated;
				/// <summary>
				/// Fires when the preview thumbnail for this element has been updated
				/// </summary>
				event EventHandler ^ThumbnailChanged;
				/// <summary>
				/// Fires when the size of this element has been adjusted by the user
				/// </summary>
				event EventHandler ^SizeChanged;


				#pragma endregion

			private:
				PointF _location;
				SizeF _size;
				String ^_name;
				TopoGraphicxGIS::Layout::ResizeStyle _resizeStyle = safe_cast<TopoGraphicxGIS::Layout::ResizeStyle>(0);
				Bitmap ^_thumbNail;
				bool _resizing = false;

				/// <summary>
				/// Gets or sets the name of the element
				/// </summary>
			public:
				[Browsable(true), Category("Layout")]
				property String ^Name
				{
					String ^get();
					void set(String ^value);
				}

				/// <summary>
				/// Gets the thumbnail that appears in the LayoutListView
				/// </summary>
				[Browsable(false)]
				property Bitmap ^ThumbNail
				{
					Bitmap ^get();
				private:
					void set(Bitmap ^value);
				}

				/// <summary>
				/// Disables updating redraw when resizing.
				/// </summary>
				[Browsable(false)]
				property bool Resizing
				{
					bool get();
					void set(bool value);
				}

				/// <summary>
				/// Indicates if this element can handle redraw events on resize
				/// </summary>
				[Browsable(false)]
				property TopoGraphicxGIS::Layout::ResizeStyle ResizeStyle
				{
					TopoGraphicxGIS::Layout::ResizeStyle get();
					void set(TopoGraphicxGIS::Layout::ResizeStyle value);
				}

				 /// <summary>
				/// Gets or sets the location of the top left corner of the control in 1/100 of an inch paper coordinants
				/// </summary>
				[Browsable(false)]
				property PointF LocationF
				{
					PointF get();
					void set(PointF value);
				}

				/// <summary>
				/// Gets or sets the location of the top left corner of the control in 1/100 of an inch paper coordinants
				/// </summary>
				[Browsable(true), Category("Layout")]
				property System::Drawing::Point ^Location
				{
					System::Drawing::Point ^get();
					void set(System::Drawing::Point ^value);
				}

				/// <summary>
				/// Gets or sets the size of the element in 1/100 of an inch paper coordinants
				/// </summary>
				[Browsable(true), Category("Layout")]
				property SizeF Size
				{
					SizeF get();
					void set(SizeF value);
				}

				/// <summary>
				/// Gets or sets the rectangle of the element in 1/100th of an inch paper coordinants
				/// </summary>
				[Browsable(false)]
				property RectangleF Rectangle
				{
					RectangleF get();
					void set(RectangleF value);
				}

				/// <summary>
				/// Returns true if the point in paper coordinants intersects with the rectangle of the element
				/// </summary>
				/// <param name="paperPoint"></param>
				/// <returns></returns>
				bool IntersectsWith(PointF ^paperPoint);

				/// <summary>
				/// Returns true if the rectangle in paper coordinants intersects with the rectangle of the the element
				/// </summary>
				/// <param name="paperRectangle"></param>
				/// <returns></returns>
				bool IntersectsWith(RectangleF paperRectangle);

				/// <summary>
				/// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
				/// </summary>
				/// <param name="g">The graphics object to draw to</param>
				/// <param name="printing">If true then we a actually printing not previewing so we should make it as high quality as possible</param>
				virtual void Draw(Graphics ^g, bool printing) abstract;

				/// <summary>
				/// Causes the element to be refreshed
				/// </summary>
				virtual void RefreshElement();

				/// <summary>
				/// This returns the objects name as a string
				/// </summary>
				virtual String ^ToString() override;

				/// <summary>
				/// Call this when it needs to updated
				/// </summary>
			protected:
				virtual void OnInvalidate();

				/// <summary>
				/// Fires when the size of the element changes
				/// </summary>
				virtual void OnSizeChanged();

				/// <summary>
				/// Fires when the thumbnail gets modified
				/// </summary>
				virtual void OnThumbnailChanged();

				/// <summary>
				/// Updates the thumbnail when needed
				/// </summary>
				virtual void UpdateThumbnail();
			};
		}
	}
}
