#pragma once

using namespace System;

#include "IMapView.h"
#include "ToolModes.h"
#include "Legend/Legend.h"
#include "/TopoGraphicxGIS20/Drawing/ISelectable.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Components { ref class ILegend; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/7/2008 10:09:46 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// IBasicMap
		/// </summary>
		public interface class IBasicMap : IMapView, ISelectable
		{


			#pragma region Methods

			/// <summary>
			/// Converts a point from client coordinates to screen coordinates.
			/// </summary>
			/// <param name="position">The client location.</param>
			/// <returns>A System.Drawing.Point in screen coordinates</returns>
			/// System::Drawing::Point ^PointToScreen(System::Drawing::Point ^position);

			/// <summary>
			/// Converst a point from screen coordinates to client coordinates
			/// </summary>
			/// <param name="position">The System.Drawing.Point representing the screen position</param>
			/// <returns>The System.Drawing.Point</returns>
			/// System::Drawing::Point ^PointToClient(System::Drawing::Point ^position);

			/// <summary>
			/// Invalidates the entire Map control, forcing it to redraw itself from the back buffer stencils.
			/// This is good for drawing on top of the map, or when a layer is visible or not.  If you need
			/// to change the colorscheme as well 
			/// </summary>
			/// void Invalidate();

			/// <summary>
			/// Invalidates the specified clipRectangle so that only that small region needs
			/// to redraw itself.
			/// </summary>
			/// <param name="clipRectangle"></param>
			/// void Invalidate(Rectangle ^clipRectangle);

			/// <summary>
			/// Causes the Map to attempt to open a new layer with the default layer handler,
			/// and add the layer to the map.
			/// </summary>
			void OpenLayer();


			/// <summary>
			/// Instructs the map to update the specified clipRectangle by drawing it to the back buffer.
			/// </summary>
			/// <param name="clipRectangle"></param>
			void RefreshMap(Rectangle ^clipRectangle);


			/// <summary>
			/// Instructs the map to change the perspective to include the entire drawing content, and
			/// in the case of 3D maps, changes the perspective to look from directly overhead.
			/// </summary>
			void ZoomToMaxExtent();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the bounding rectangle representing this map in screen coordinates
			/// </summary>
			property Rectangle ^Bounds{Rectangle ^get();}

			/// <summary>
			/// Gets an image that has been buffered
			/// </summary>
			property Image ^BufferedImage{Image ^get();}



			/// <summary>
			/// Gets the client rectangle of the map control
			/// </summary>
			property Rectangle ^ClientRectangle{Rectangle ^get();}

			/// <summary>
			/// Gets or sets the current tool mode.  This rapidly enables or disables specific tools to give
			/// a combination of functionality.  Selecting None will disable all the tools, which can be
			/// enabled manually by enabling the specific tool in the GeoTools dictionary.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets which tool or combination of tools are enabled on the map.")]
			property ToolModes CursorMode{ToolModes get(); void set(ToolModes value);}

			/// <summary>
			/// Gets the geographic bounds of all of the different data layers currently visible on the map.
			/// </summary>
			property IEnvelope ^Envelope{IEnvelope ^get();}

			/// <summary>
			/// Gets the height of the control
			/// </summary>
			property int Height{int get();}


			/// <summary>
			/// Gets the screen coordinates of the 
			/// </summary>
			property int Left{int get();}

			/// <summary>
			/// Gets the legend, if any, associated with this map control.
			/// </summary>
			property ILegend ^Legend{ILegend ^get(); void set(ILegend ^value);}

			/// <summary>
			/// A MapFrame
			/// </summary>
			property IFrame ^MapFrame{IFrame ^get();}


			/// <summary>
			/// Gets the screen coordinates of the top of this control
			/// </summary>
			property int Top{int get();}



			/// <summary>
			/// Gets the width of the control
			/// </summary>
			property int Width{int get();}














			#pragma endregion



		};
	}
}
