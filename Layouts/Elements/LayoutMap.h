#pragma once

#include "LayoutElement.h"
#include "../LayoutEnums.h"
//#include "C:/TopoGraphicxGIS20/Geometries/IEnvelope.h"
#include "C:/TopoGraphicxGIS20/Map/Components/Map.h"
#include "C:/TopoGraphicxGIS20/Geometries/Envelope.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout.Elements.LayoutMap
// Description:  The TopoGraphicxGIS LayoutMap element, the map 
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
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{
			/// <summary>
			/// A layout control that draws the content from a map control so that it can be printed
			/// </summary>
			public ref class LayoutMap : LayoutElement
			{
			private:
				Envelope ^_envelope;
//				CDMapper::MapWrapper^ _mapWrapper;
				Map::MapControl ^_mapControl;
				RectangleF ^_oldRectangle;
				Bitmap ^_buffer;
				bool _extentChanged = true;

				#pragma region ------------------ Public Properties

				/// <summary>
				/// The geographic envelope to be shown by the layout
				/// </summary>
			public:
				[Browsable(false)]
				property Envelope ^Envelope
				{
					virtual Geometries::Envelope ^get();
					virtual void set(Geometries::Envelope ^value);
				}

				/// <summary>
				/// The map control that generates the printable content
				/// </summary>
				[Browsable(false)]
				property Map::MapControl ^MapControl
				{
					Map::MapControl ^get();
					void set(Map::MapControl ^value);
				}

				/// <summary>
				/// A mathematical calculation using the map
				/// </summary>
				[Browsable(true), Category("Map")]
				property int Scale
				{
					virtual int get();
					virtual void set(int value);
				}

			private:
				double UnitMeterConversion();

				#pragma endregion

			public:
				#pragma region ------------------- methods

				/// <summary>
				/// The constructor to build a new LayoutMap control
				/// </summary>
				LayoutMap();

				/// <summary>
				/// Constructor
				/// </summary>
				LayoutMap(Map::MapControl ^mapControl);
//				LayoutMap(CDMapper::MapWrapper^ mapWrapper);
				/// <summary>
				/// Updates the size of the control
				/// </summary>
			protected:
				virtual void OnSizeChanged() override;

				/// <summary>
				/// Zooms the map to the fullextent of all available layers
				/// </summary>
			public:
				virtual void ZoomToFullExtent();

				/// <summary>
				/// Zooms the map to the extent of the current view
				/// </summary>
				virtual void ZoomViewExtent();

				/// <summary>
				/// Pans the map
				/// </summary>
				/// <param name="x">The amount to pan the map in the X-axis in map coord</param>
				/// <param name="y">The amount to pan the map in the Y-axis in map coord</param>
				virtual void PanMap(double x, double y);

				/// <summary>
				/// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
				/// </summary>
				/// <param name="g">The graphics object to draw to</param>
				/// <param name="printing">Boolean, true if the drawing is printing to an actual page</param>
				virtual void Draw(Graphics ^g, bool printing) override;

				#pragma endregion
			};
		}
	}
}
