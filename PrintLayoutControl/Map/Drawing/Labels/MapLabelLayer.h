#pragma once

#include "IMapLabelLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class ClipArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class MapArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapFeatureLayer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/17/2008 10:20:46 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Linq;
using namespace System::Data;
using namespace System::ComponentModel;
namespace Point = TopoGraphicxGIS::Geometries::Point;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// GeoLabelLayer
		/// </summary>
		public ref class MapLabelLayer : LabelLayer, IMapLabelLayer
		{
			#pragma region Events

			/// <summary>
			/// Fires an event that indicates to the parent map-frame that it should first
			/// redraw the specified clip
			/// </summary>
		public:
			event EventHandler<ClipArgs^> ^BufferChanged;

			#pragma endregion

			#pragma region Private Variables

		private:
			bool _isInitialized = false;
			Image ^_backBuffer; // draw to the back buffer, and swap to the stencil when done.
			Image ^_stencil; // draw features to the stencil
			IEnvelope ^_bufferExtent; // the geographic extent of the current buffer.
			Rectangle ^_bufferRectangle;
			int _chunkSize = 0;
			/// <summary>
			/// The existing labels, accessed for all map label layers, not just this instance
			/// </summary>
		public:
			static List<RectangleF^> ^ExistingLabels; // for collision prevention, tracks existing labels.
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeoLabelLayer
			/// </summary>
			MapLabelLayer();

			/// <summary>
			/// Creates a new label layer based on the specified featureset
			/// </summary>
			/// <param name="inFeatureSet"></param>
			MapLabelLayer(IFeatureSet ^inFeatureSet);

			/// <summary>
			/// Creates a new label layer based on the specified feature layer
			/// </summary>
			/// <param name="inFeatureLayer">The feature layer to build layers from</param>
			MapLabelLayer(IFeatureLayer ^inFeatureLayer);

		private:
			void Configure();


			#pragma endregion

			#pragma region Methods



			/// <summary>
			/// Call StartDrawing before using this.
			/// </summary>
			/// <param name="rectangles">The rectangular region in pixels to clear.</param>
			/// <param name= "color">The color to use when clearing.  Specifying transparent
			/// will replace content with transparent pixels.</param>
		public:
			void Clear(List<Rectangle^> ^rectangles, Color ^color);




			/// <summary>
			/// This will draw any features that intersect this region.  To specify the features
			/// directly, use OnDrawFeatures.  This will not clear existing buffer content.
			/// For that call Initialize instead.
			/// </summary>
			/// <param name="args">A GeoArgs clarifying the transformation from geographic to image space</param>
			/// <param name="regions">The geographic regions to draw</param>
			virtual void DrawRegions(MapArgs ^args, List<IEnvelope^> ^regions) sealed;

			/// <summary>
			/// If useChunks is true, then this method
			/// </summary>
			/// <param name="args">The GeoArgs that control how these features should be drawn.</param>
			/// <param name="features">The features that should be drawn.</param>
			/// <param name="clipRectangles">If an entire chunk is drawn and an update is specified, this clarifies the changed rectangles.</param>
			/// <param name="useChunks">Boolean, if true, this will refresh the buffer in chunks.</param>
			virtual void DrawFeatures(MapArgs ^args, List<IFeature^> ^features, List<Rectangle^> ^clipRectangles, bool useChunks);

			// This draws the individual line features
		private:
			void DrawFeatures(MapArgs ^e, IEnumerable<IFeature^> ^features);


			static bool Collides(RectangleF ^rectangle, IEnumerable<RectangleF^> ^drawnRectangles);





			/// <summary>
			/// Draws a label on a polygon with various different methods
			/// </summary>
			/// <param name="e"></param>
			/// <param name="g"></param>
			/// <param name="f"></param>
			/// <param name="category"></param>
			/// <param name="selected"></param>
			/// <param name="existingLabels"></param>
			static void DrawPolygonFeature(MapArgs ^e, Graphics ^g, IFeature ^f, ILabelCategory ^category, bool selected, List<RectangleF^> ^existingLabels);

			static void CollisionDraw(String ^txt, Graphics ^g, ILabelSymbolizer ^symb, MapArgs ^e, RectangleF ^labelBounds, List<RectangleF^> ^existingLabels);

			static RectangleF ^PlacePolygonLabel(IBasicGeometry ^geom, MapArgs ^e, SizeF ^labelSize, ILabelSymbolizer ^symb);

			static void DrawPointFeature(MapArgs ^e, Graphics ^g, IFeature ^f, ILabelCategory ^category, bool selected, List<RectangleF^> ^existingLabels);



			static RectangleF ^PlacePointLabel(IBasicGeometry ^f, MapArgs ^e, SizeF ^labelSize, ILabelSymbolizer ^symb);


			static void DrawLineFeature(MapArgs ^e, Graphics ^g, IFeature ^f, ILabelCategory ^category, bool selected, List<RectangleF^> ^existingLabels);

			static RectangleF ^PlaceLineLabel(IBasicGeometry ^lineString, SizeF ^labelSize, MapArgs ^e, ILabelSymbolizer ^symb);

			static PointF ^Position(ILabelSymbolizer ^symb, SizeF ^size);



			/// <summary>
			/// Draws labels in a specified rectangle
			/// </summary>
			/// <param name="g">The graphics object to draw to</param>
			/// <param name="labelText">The label text to draw</param>
			/// <param name="labelBounds">The rectangle of the label</param>
			/// <param name="symb">the Label Symbolizer to use when drawing the label</param>
			static void DrawLabel(Graphics ^g, String ^labelText, RectangleF ^labelBounds, ILabelSymbolizer ^symb);

			static String ^GetLabelText(IFeature ^feature, ILabelCategory ^category);

			/// <summary>
			/// Indicates that the drawing process has been finalized and swaps the back buffer
			/// to the front buffer.
			/// </summary>
		public:
			void FinishDrawing();

			///// <summary>
			///// This begins the process of drawing features in the given geographic regions
			///// to the buffer, where the transform is specified by the GeoArgs.  This also
			///// configures the size of the buffer and the geographic extents based on 
			///// the input args.
			///// </summary>
			//public virtual void Initialize(MapArgs args, List<IEnvelope> regions)
			//{
			//    BufferEnvelope = args.GeographicExtents.Copy();
			//    BufferRectangle = args.ImageRectangle;
			//    Buffer = new Bitmap(args.ImageRectangle.Width, args.ImageRectangle.Height);
			//    StartDrawing(true); // set-up the back buffer, preserving what we can
			//   // this.Clear(regions); // clear the regions to draw in
			//    DrawRegions(args, regions); // actually do the drawing.
			//    FinishDrawing();
			//    List<Rectangle> clipRects = args.ProjToPixel(regions);
			//    OnBufferChanged(clipRects);
			//}



			/// <summary>
			/// Copies any current content to the back buffer so that drawing should occur on the
			/// back buffer (instead of the fore-buffer).  Calling draw methods without
			/// calling this may cause exceptions.
			/// </summary>
			/// <param name="preserve">Boolean, true if the front buffer content should be copied to the back buffer 
			/// where drawing will be taking place.</param>
			void StartDrawing(bool preserve);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the back buffer that will be drawn to as part of the initialization process.
			/// </summary>
			[ShallowCopy, Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Image ^BackBuffer
			{
				Image ^get();
				void set(Image ^value);
			}

			/// <summary>
			/// Gets the current buffer.
			/// </summary>
			[ShallowCopy, Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Image ^Buffer
			{
				Image ^get();
				void set(Image ^value);
			}

			/// <summary>
			/// Gets or sets the geographic region represented by the buffer
			/// Calling Initialize will set this automatically.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IEnvelope ^BufferEnvelope
			{
				IEnvelope ^get();
				void set(IEnvelope ^value);
			}

			/// <summary>
			/// Gets or sets the rectangle in pixels to use as the back buffer.
			/// Calling Initialize will set this automatically.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Rectangle ^BufferRectangle
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// Gets or sets the maximum number of labels that will be rendered before
			/// refreshing the screen.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property int ChunkSize
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the MapFeatureLayer that this label layer is attached to.
			/// </summary>
			[ShallowCopy, Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IMapFeatureLayer ^FeatureLayer
			{
				virtual IMapFeatureLayer ^get() sealed new;
				virtual void set(IMapFeatureLayer ^value) sealed new;
			}


			/// <summary>
			/// Gets or sets whether or not this layer has been initialized.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsInitialized
			{
				bool get() new;
				void set(bool value) new;
			}



			#pragma endregion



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
			/// Occurs when a new drawing is started, but after the BackBuffer has been established.
			/// </summary>
			virtual void OnStartDrawing();



		};
	}
}
