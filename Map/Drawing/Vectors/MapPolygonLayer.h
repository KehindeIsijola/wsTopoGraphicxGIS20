#pragma once

#include "IMapPolygonLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class ClipArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class MapArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapLabelLayer; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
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
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in September, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Linq;
using namespace System::Diagnostics;

namespace TopoGraphicxGIS
{
	namespace Map
	{
		/// <summary>
		/// A layer with drawing characteristics for LineStrings
		/// </summary>
		public ref class MapPolygonLayer : PolygonLayer, IMapPolygonLayer
		{

			#pragma region Events

			/// <summary>
			/// Fires an event that indicates to the parent map-frame that it should first
			/// redraw the specified clip
			/// </summary>
		public:
			event EventHandler<ClipArgs^> ^BufferChanged;


			#pragma endregion

			#pragma region Private variables


			// All the lists of pens to use for drawing the various stages
			// private List<Pen> _scaledPens;


		private:
			static constexpr int Selected = 1;
			static constexpr int X = 0;
			static constexpr int Y = 1;
			initonly Rectangle ^_drawingBounds = gcnew Rectangle(-32000, -32000, 64000, 64000);
			Image ^_backBuffer; // draw to the back buffer, and swap to the stencil when done.
			Image ^_stencil; // draw features to the stencil
			IEnvelope ^_bufferExtent; // the geographic extent of the current buffer.
			Rectangle ^_bufferRectangle;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Constructor
			/// </summary>
			/// <param name="inFeatureSet"></param>
		public:
			MapPolygonLayer(IFeatureSet ^inFeatureSet);


			/// <summary>
			/// Constructor that also shows progress
			/// </summary>
			/// <param name="featureSet">A featureset that contains lines</param>
			/// <param name="container">An IContainer that the line layer should be created in</param>
			MapPolygonLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container);

			/// <summary>
			/// Constructor that also shows progress
			/// </summary>
			/// <param name="featureSet">A featureset that contains lines</param>
			/// <param name="container">An IContainer that the line layer should be created in</param>
			/// <param name="notFinished"></param>
			MapPolygonLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container, bool notFinished);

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
			/// This is testing the idea of using an input parameter type that is marked as out
			/// instead of a return type.
			/// </summary>
			/// <param name="result">The result of the creation</param>
			/// <returns>Boolean, true if a layer can be created</returns>
			virtual bool CreateLayerFromSelectedFeatures([System::Runtime::InteropServices::Out] IFeatureLayer ^%result) override;
			/// <summary>
			/// This is the strong typed version of the same process that is specific to geo point layers.
			/// </summary>
			/// <param name="result">The new GeoPointLayer to be created</param>
			/// <returns>Boolean, true if there were any values in the selection</returns>
			virtual bool CreateLayerFromSelectedFeatures([System::Runtime::InteropServices::Out] MapPolygonLayer ^%result);

			/// <summary>
			/// If useChunks is true, then this method
			/// </summary>
			/// <param name="args">The GeoArgs that control how these features should be drawn.</param>
			/// <param name="features">The features that should be drawn.</param>
			/// <param name="clipRectangles">If an entire chunk is drawn and an update is specified, this clarifies the changed rectangles.</param>
			/// <param name="useChunks">Boolean, if true, this will refresh the buffer in chunks.</param>
			virtual void DrawFeatures(MapArgs ^args, List<IFeature^> ^features, List<Rectangle^> ^clipRectangles, bool useChunks);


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
			void FinishDrawing();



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
			/// Gets or sets the label layer that is associated with this polygon layer.
			/// </summary>
			[ShallowCopy, Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IMapLabelLayer ^LabelLayer
			{
				virtual IMapLabelLayer ^get() sealed new;
				virtual void set(IMapLabelLayer ^value) sealed new;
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
			/// A default method to generate a label layer.
			/// </summary>
			virtual void OnCreateLabels() override;

			/// <summary>
			/// Occurs when a new drawing is started, but after the BackBuffer has been established.
			/// </summary>
			virtual void OnStartDrawing();

			#pragma endregion

			#pragma region Private Functions

			// This draws the individual line features
		private:
			void DrawFeatures(MapArgs ^e, IEnumerable<IFeature^> ^features);

			/// <summary>
			/// Draws the GraphicsPaths.  Before we were effectively "re-creating" the same geometric
			/// </summary>
			/// <param name="e"></param>
			/// <param name="fillPaths"></param>
			/// <param name="borderPaths"></param>
			void DrawPaths(MapArgs ^e, IList<GraphicsPath^> ^fillPaths, IList<GraphicsPath^> ^borderPaths);

			void BuildPaths(MapArgs ^e, IEnumerable<IFeature^> ^features, List<GraphicsPath^> ^%fillPaths, List<GraphicsPath^> ^%borderPaths);

			/// <summary>
			/// Appends the specified polygon to the graphics path.
			/// </summary>
			static void BuildPolygon(IFeature ^f, GraphicsPath ^fillPath, GraphicsPath ^borderPath, MapArgs ^args, bool clip);





			#pragma endregion






		};
	}
}
