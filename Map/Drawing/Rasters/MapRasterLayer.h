#pragma once

#include "IMapRasterLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class ClipArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class MapArgs; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/25/2008 2:46:23 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// GeoImageLayer
		/// </summary>
		public ref class MapRasterLayer : RasterLayer, IMapRasterLayer
		{
			#pragma region Events

			/// <summary>
			/// Fires an event that indicates to the parent map-frame that it should first
			/// redraw the specified clip
			/// </summary>
		public:
			virtual event EventHandler<ClipArgs^> ^BufferChanged;

			#pragma endregion

			#pragma region Private Variables

		private:
			bool _isInitialized = false;
			ImageData ^_baseImage;
			Image ^_backBuffer; // draw to the back buffer, and swap to the stencil when done.
			Image ^_stencil; // draw features to the stencil
			IEnvelope ^_bufferExtent; // the geographic extent of the current buffer.
			Rectangle ^_bufferRectangle;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeoImageLayer
			/// </summary>
		public:
			MapRasterLayer(IRaster ^baseRaster, ImageData ^baseImage);

			/// <summary>
			/// Creates a new instance of a GeoImageLayer
			/// </summary>
			/// <param name="baseRaster">The raster data</param>
			/// <param name="baseImage">The image to draw as a layer</param>
			/// <param name="container">The Layers collection that keeps track of the image layer</param>
			MapRasterLayer(IRaster ^baseRaster, ImageData ^baseImage, ICollection<ILayer^> ^container);

		private:
			void Configure(ImageData ^baseImage);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Call StartDrawing before using this.
			/// </summary>
			/// <param name="rectangles">The rectangular region in pixels to clear.</param>
			/// <param name= "color">The color to use when clearing.  Specifying transparent
			/// will replace content with transparent pixels.</param>
		public:
			virtual void Clear(List<Rectangle^> ^rectangles, Color ^color) sealed;

			/// <summary>
			/// This will draw any features that intersect this region.  To specify the features
			/// directly, use OnDrawFeatures.  This will not clear existing buffer content.
			/// For that call Initialize instead.
			/// </summary>
			/// <param name="args">A GeoArgs clarifying the transformation from geographic to image space</param>
			/// <param name="regions">The geographic regions to draw</param>
			/// <returns>The list of rectangular areas that match the specified regions</returns>
			virtual void DrawRegions(MapArgs ^args, List<IEnvelope^> ^regions) sealed;



			/// <summary>
			/// Indicates that the drawing process has been finalized and swaps the back buffer
			/// to the front buffer.
			/// </summary>
			virtual void FinishDrawing() sealed;

			/// <summary>
			/// Copies any current content to the back buffer so that drawing should occur on the
			/// back buffer (instead of the fore-buffer).  Calling draw methods without
			/// calling this may cause exceptions.
			/// </summary>
			/// <param name="preserve">Boolean, true if the front buffer content should be copied to the back buffer 
			/// where drawing will be taking place.</param>
			virtual void StartDrawing(bool preserve) sealed;


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the back buffer that will be drawn to as part of the initialization process.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), ShallowCopy]
			property Image ^BackBuffer
			{
				virtual Image ^get() sealed;
				virtual void set(Image ^value) sealed;
			}

			/// <summary>
			/// Gets the current buffer.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), ShallowCopy]
			property Image ^Buffer
			{
				virtual Image ^get() sealed;
				virtual void set(Image ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the geographic region represented by the buffer
			/// Calling Initialize will set this automatically.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), ShallowCopy]
			property IEnvelope ^BufferEnvelope
			{
				virtual IEnvelope ^get() sealed;
				virtual void set(IEnvelope ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the rectangle in pixels to use as the back buffer.
			/// Calling Initialize will set this automatically.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), ShallowCopy]
			property Rectangle ^BufferRectangle
			{
				virtual Rectangle ^get() sealed;
				virtual void set(Rectangle ^value) sealed;
			}

			/// <summary>
			/// Gets or sets whether the image layer is initialized
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsInitialized
			{
				virtual bool get() sealed new;
				virtual void set(bool value) sealed new;
			}



			#pragma endregion



			#pragma region Protected Methods

			/// <summary>
			/// Fires the OnBufferChanged event
			/// </summary>
			/// <param name="clipRectangles">The System.Drawing.Rectangle in pixels</param>
		protected:
			virtual void OnBufferChanged(List<Rectangle^> ^clipRectangles);

			/// <summary>
			/// Indiciates that whatever drawing is going to occur has finished and the contents
			/// are about to be flipped forward to the front buffer.
			/// </summary>
			virtual void OnFinishDrawing();


			/// <summary>
			/// This ensures that when the symbolic content for the layer is updated that we re-load the image.
			/// </summary>
			virtual void OnItemChanged() override;


			/// <summary>
			/// Occurs when a new drawing is started, but after the BackBuffer has been established.
			/// </summary>
			virtual void OnStartDrawing();






			#pragma endregion

			#pragma region Private Methods

			/// <summary>
			/// This draws to the back buffer.  If the Backbuffer doesn't exist, this will create one.
			/// This will not flip the back buffer to the front.
			/// </summary>
			/// <param name="args"></param>
			/// <param name="regions"></param>
			/// <param name="clipRectangles"></param>
		private:
			void DrawWindows(MapArgs ^args, IList<IEnvelope^> ^regions, IList<Rectangle^> ^clipRectangles);

			#pragma endregion


		};
	}
}
