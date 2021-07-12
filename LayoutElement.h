#pragma once

#include <string>
#include "tangible_event.h"

//********************************************************************************************************
// Product Name: MapWindow.Layout
// Description:  The MapWindow ILayoutElement the interface used by all elements that can be added to the layout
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
// The Original Code is MapWindow.dll Version 6.0
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Jul, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************


			/// <summary>
			/// The interface for all elements that can be added to the layout control
			/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Serializable] public abstract class LayoutElement
			class LayoutElement
			{
		//		#region Events

				/// <summary>
				/// Fires when the layout element is invalidated
				/// </summary>
			public:
				TangibleEvent<EventHandler> *Invalidated = new TangibleEvent<EventHandler>();
				/// <summary>
				/// Fires when the preview thumbnail for this element has been updated
				/// </summary>
				TangibleEvent<EventHandler> *ThumbnailChanged = new TangibleEvent<EventHandler>();
				/// <summary>
				/// Fires when the size of this element has been adjusted by the user
				/// </summary>
				TangibleEvent<EventHandler> *SizeChanged = new TangibleEvent<EventHandler>();


		//		#endregion

			private:
				CPoint *_location;
				SizeF *_size;
				std::wstring _name;
				ResizeStyle _resizeStyle = static_cast<ResizeStyle>(0);
				Bitmap *_thumbNail;
				bool _resizing = false;

				/// <summary>
				/// Gets or sets the name of the element
				/// </summary>
			public:
				virtual ~LayoutElement()
				{
					delete _location;
					delete _size;
					delete _thumbNail;
				}

//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Browsable(true),Category("Layout")] public String Name
				std::wstring getName() const;
				void setName(const std::wstring &value);

				/// <summary>
				/// Gets the thumbnail that appears in the LayoutListView
				/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Browsable(false)] public Bitmap ThumbNail
				Bitmap *getThumbNail() const;
				private:
				void setThumbNail(Bitmap *value);

				/// <summary>
				/// Disables updating redraw when resizing.
				/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Browsable(false)] public bool Resizing
				bool getResizing() const;
				void setResizing(bool value);

				/// <summary>
				/// Indicates if this element can handle redraw events on resize
				/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Browsable(false)] public ResizeStyle ResizeStyle
				ResizeStyle getResizeStyle() const;
				void setResizeStyle(ResizeStyle value);

				 /// <summary>
				/// Gets or sets the location of the top left corner of the control in 1/100 of an inch paper coordinants
				/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Browsable(false)] public PointF LocationF
				CPoint *getLocationF() const;
				void setLocationF(CPoint *value);

				/// <summary>
				/// Gets or sets the location of the top left corner of the control in 1/100 of an inch paper coordinants
				/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Browsable(true), Category("Layout")] public Point Location
				CPoint *getLocation() const;
				void setLocation(CPoint *value);

				/// <summary>
				/// Gets or sets the size of the element in 1/100 of an inch paper coordinants
				/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Browsable(true),Category("Layout")] public SizeF Size
				SizeF *getSize() const;
				void setSize(Size *value);

				/// <summary>
				/// Gets or sets the rectangle of the element in 1/100th of an inch paper coordinants
				/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Browsable(false)] public RectangleF Rectangle
				Rectangle *getRectangle() const;
				void setRectangle(Rectangle *value);

				/// <summary>
				/// Returns true if the point in paper coordinants intersects with the rectangle of the element
				/// </summary>
				/// <param name="paperPoint"></param>
				/// <returns></returns>
				bool IntersectsWith(PointF *paperPoint);

				/// <summary>
				/// Returns true if the rectangle in paper coordinants intersects with the rectangle of the the element
				/// </summary>
				/// <param name="paperRectangle"></param>
				/// <returns></returns>
				bool IntersectsWith(Rectangle *paperRectangle);

				/// <summary>
				/// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
				/// </summary>
				/// <param name="g">The graphics object to draw to</param>
				/// <param name="printing">If true then we a actually printing not previewing so we should make it as high quality as possible</param>
				virtual void Draw(Graphics *g, bool printing) = 0;

				/// <summary>
				/// Causes the element to be refreshed
				/// </summary>
				virtual void RefreshElement();

				/// <summary>
				/// This returns the objects name as a string
				/// </summary>
				std::wstring ToString() override;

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
