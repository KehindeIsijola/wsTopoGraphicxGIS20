#pragma once

#include "IMapLineLayer.h"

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
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Linq;

namespace TopoGraphicxGIS
{
	namespace Map
	{
		/// <summary>
		/// A layer with drawing characteristics for LineStrings
		/// </summary>
		public ref class MapLineLayer : LineLayer, IMapLineLayer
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

		private:
			static constexpr int SELECTED = 1;
			Image ^_backBuffer; // draw to the back buffer, and swap to the stencil when done.
			Image ^_stencil; // draw features to the stencil
			IEnvelope ^_bufferExtent; // the geographic extent of the current buffer.
			initonly Rectangle ^_drawingBounds = gcnew Rectangle(-32000, -32000, 64000, 64000);
			Rectangle ^_bufferRectangle;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Constructor
			/// </summary>
			/// <param name="inFeatureSet"></param>
		public:
			MapLineLayer(IFeatureSet ^inFeatureSet);


			/// <summary>
			/// Constructor that also shows progress
			/// </summary>
			/// <param name="featureSet">A featureset that contains lines</param>
			/// <param name="container">An IContainer that the line layer should be created in</param>
			MapLineLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container);

			/// <summary>
			/// Creates a GeoLineLayer constructor, but passes the boolean notFinished variable to indicate
			/// whether or not this layer should fire the FinishedLoading event.
			/// </summary>
			/// <param name="featureSet"></param>
			/// <param name="container"></param>
			/// <param name="notFinished"></param>
			MapLineLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container, bool notFinished);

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
			virtual bool CreateLayerFromSelectedFeatures([System::Runtime::InteropServices::Out] MapLineLayer ^%result);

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
			/// Builds a linestring into the graphics path, using minX, maxY, dx and dy for the transformations.
			/// </summary>
			/// <param name="path"></param>
			/// <param name="ls"></param>
			/// <param name="minX"></param>
			/// <param name="maxY"></param>
			/// <param name="dx"></param>
			/// <param name="dy"></param>
		internal:
			static void BuildLineString(GraphicsPath ^path, IBasicLineString ^ls, double minX, double maxY, double dx, double dy);


			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the back buffer that will be drawn to as part of the initialization process.
			/// </summary>
		public:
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
			[ShallowCopy, Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IEnvelope ^BufferEnvelope
			{
				IEnvelope ^get();
				void set(IEnvelope ^value);
			}

			/// <summary>
			/// Gets or sets the rectangle in pixels to use as the back buffer.
			/// Calling Initialize will set this automatically.
			/// </summary>
			[ShallowCopy, Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Rectangle ^BufferRectangle
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// Gets or sets the label layer that is associated with this line layer.
			/// </summary>
			[ShallowCopy]
			property IMapLabelLayer ^LabelLayer
			{
				virtual IMapLabelLayer ^get() sealed new;
				virtual void set(IMapLabelLayer ^value) sealed new;

			}

			/// <summary>
			/// Gets an integer number of chunks for this layer.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property int NumChunks
			{
				int get();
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
			/// A default method to generate a label layer.
			/// </summary>
			virtual void OnCreateLabels() override;



			/// <summary>
			/// Occurs when a new drawing is started, but after the BackBuffer has been established.
			/// </summary>
			virtual void OnStartDrawing();

			#pragma endregion

			#pragma region Private Methods

			// This draws the individual line features
		private:
			void DrawFeatures(MapArgs ^e, IEnumerable<IFeature^> ^features);

			static void FastBuildLine(GraphicsPath ^graphPath, IFeature ^f, double minX, double maxY, double dx, double dy);

			#pragma endregion




		};
	}
}
