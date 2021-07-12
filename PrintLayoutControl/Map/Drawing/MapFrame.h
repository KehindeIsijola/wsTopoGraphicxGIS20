#pragma once

//#include "IMapFrame.h"
#include "MapFrame.h"
#include "Vectors/ClipArgs.h"
#include "MapLayerCollection.h"
#include "MapGroup.h"
#include "MapArgs.h"
#include "MapLayer.h"
#include "Labels/MapLabelLayer.h"
#include "MapGroup.h"
#include "Vectors/IMapFeatureLayer.h"
#include "MapLayerCollection.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Envelope.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Drawing/LayerFrame.h"
//#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Geometries/IRectangle.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Layouts/Components/MapWrapper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class ClipArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class MapArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapLayer; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapLayerCollection; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/19/2008 9:37:01 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// A MapFrame accomplishes two things.  Firstly, it organizes the layers to be drawn, and establishes the geographic
		/// extents.  Secondly, it hosts the back-buffer image that can be larger than the component that
		/// this map frame would normally be drawn to.  When it receives instructions to paint itself, the client rectangle
		/// will automatically end up behaving like a clip rectangle.
		/// 
		/// </summary>
		public ref class MapFrame : LayerFrame/*, IMapFrame*/
		{
			#pragma region Events

			/// <summary>
			/// Occurs after changes have been made to the back buffer that affect the viewing area of the screen,
			/// thereby requiring an invalidation.
			/// </summary>
		public:
			virtual event EventHandler ^ScreenUpdated;

			/// <summary>
			/// Occurs after every one of the zones, chunks and stages has finished rendering to a stencil.
			/// </summary>
			virtual event EventHandler ^FinishedRefresh;

			/// <summary>
			/// Occurs when the buffer content has been altered and any containing maps should quick-draw
			/// from the buffer, followed by the tool drawing.
			/// </summary>
			virtual event EventHandler<ClipArgs^> ^BufferChanged;


			#pragma endregion

			#pragma region Private Variables


		private:
			Image ^_buffer;
			Image ^_backBuffer;
			int _currentChunk = 0;
			System::Drawing::Rectangle ^_view;
			List<System::Drawing::Rectangle> ^_clipRegions;
			int _width = 0;
			int _height = 0;
			Control ^_parent;
			bool _resizing = false;
			System::Drawing::Rectangle ^_originalView;
			bool _isPanning = false;
			Timer ^_chunkTimer;
			bool _extendBuffer = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates teh default map frame, allowing the control that it belongs to to be set later.
			/// </summary>
		public:
			MapFrame();

			/// <summary>
			/// Creates a new instance of a MapFrame without specifying the extents.  The
			/// geographic extents of the world will be used.
			/// </summary>
			/// <param name="inParent">The parent control that should own this map frame.</param>
			MapFrame(Control ^inParent);

			/// <summary>
			/// Creates a new instance of MapFrame
			/// </summary>
			MapFrame(Control ^inParent, Geometries::Envelope ^inEnvelope);
		private:
			void Configure();


			void CreateBuffer();

			/// <summary>
			/// Overrides the group creation to make sure that the new group will cast its layers
			/// to the appopriate geoLayer type.
			/// </summary>
		protected:
			virtual void OnCreateGroup() override;

			/// <summary>
			/// This is not called during a resize, but rather after panning or zooming where the 
			/// view is used as a guide to update the extents.  This will also call ResetBuffer.
			/// </summary>
		public:
			virtual void ResetExtents();




			/// <summary>
			/// Re-creates the buffer based on the size of the control without changing
			/// the geographic extents.  This is used after a resize operation.
			/// </summary>
			virtual void ResetBuffer();

			/// <summary>
			/// Instructs the map frame to draw content from the specified regions to the buffer..
			/// </summary>
			/// <param name="regions">The regions to initialize.</param>
			virtual void Initialize(List<IEnvelope^> ^regions) sealed;

		private:
			static void InitializeLabels(List<IEnvelope^> ^regions, MapArgs ^args, IRenderable ^layer);

			/// <summary>
			/// Uses the current buffer and envelope to force each of the contained layers
			/// to re-draw their content.  This is useful after a zoom or size change.
			/// </summary>
		public:
			virtual void Initialize();

			/// <summary>
			/// Pans the image for this map frame.  Instead of drawing entirely new content, from all 5 zones,
			/// just the slivers of newly revealed area need to be re-drawn.
			/// </summary>
			/// <param name="shift">A System.Drawing.Point showing the amount to shift in pixels</param>
			virtual void Pan(System::Drawing::Point ^shift);

			/// <summary>
			/// When content in a geographic region needs to be invalidated
			/// </summary>
			/// <param name="region"></param>
			virtual void Invalidate(Geometries::Envelope ^region) override;


			/// <summary>
			/// Instead of using the usual buffers, this bypasses any buffering and instructs the layers
			/// to draw directly to the specified target rectangle on the graphics object.  This is useful
			/// for doing vector drawing on much larger pages.  The result will be centered in the
			/// specified target rectangle bounds.
			/// </summary>
			/// <param name="device"></param>
			/// <param name="targetRectangle"></param>
			virtual void Print(Graphics ^device, System::Drawing::Rectangle ^targetRectangle) sealed;

			/// <summary>
			/// Instead of using the usual buffers, this bypasses any buffering and instructs the layers
			/// to draw directly to the specified target rectangle on the graphics object.  This is useful
			/// for doing vector drawing on much larger pages.  The result will be centered in the
			/// specified target rectangle bounds.
			/// </summary>
			/// <param name="device"></param>
			/// <param name="targetRectangle"></param>
			/// <param name="targetEnvelope">the extents to draw to the target rectangle</param>
			virtual void Print(Graphics ^device, System::Drawing::Rectangle ^targetRectangle, Geometries::Envelope ^targetEnvelope) sealed;

		private:
			void PrintLayer(IMapLayer ^layer, MapArgs ^args);

			/// <summary>
			/// Forces this MapFrame to copy the buffers for its layers to the back-buffer.
			/// </summary>
		public:
			virtual void Invalidate() override;



			#pragma endregion

			#pragma region Component Designer generated code



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Obtains a rectangle relative to the background image by comparing
			/// the current View rectangle with the parent control's size.
			/// </summary>
			/// <param name="clip"></param>
			/// <returns></returns>
			virtual System::Drawing::Rectangle ^ParentToView(System::Drawing::Rectangle ^clip) sealed;

			/// <summary>
			/// Zooms in one notch, so that the scale becomes larger and the features become larger.
			/// </summary>
			virtual void ZoomIn() sealed;

			/// <summary>
			/// Zooms out one notch so that the scale becomes smaller and the features become smaller.
			/// </summary>
			virtual void ZoomOut() sealed;

			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets the integer that specifies the chunk that is actively being drawn
			/// </summary>
			property int CurrentChunk
			{
				virtual int get() sealed;
				virtual void set(int value) sealed;
			}

			/// <summary>
			/// This gets or sets the first clipRegion.  If more than one region needs to be set,
			/// the ClipRegions list should be used instead.
			/// </summary>
			property System::Drawing::Rectangle ^ClipRectangle
			{
				System::Drawing::Rectangle ^get();
				void set(System::Drawing::Rectangle ^value);
			}

			/// <summary>
			/// Gets or sets a set of rectangles that should be drawn during the next update
			/// </summary>
			property List<System::Drawing::Rectangle> ^ClipRegions
			{
				List<System::Drawing::Rectangle> ^get();
				void set(List<System::Drawing::Rectangle> ^value);
			}

			/// <summary>
			/// Gets or sets the geogrpahic extents to be drawn to a buffer.
			/// If "ExtendBuffer" is true, then these extents are larger
			/// than the geographic extents of the parent client,
			/// and care should be taken when using PixelToProj,
			/// as it will work differently.
			/// </summary>
			[Serialize("Extents")]
			property Geometries::Envelope ^Extents
			{
				virtual Geometries::Envelope ^get() override;
				virtual void set(Geometries::Envelope ^value) override;
			}

			/// <summary>
			/// Gets the geographic extents
			/// </summary>
			property Geometries::Envelope ^GeographicExtents
			{
				virtual Geometries::Envelope ^get();
			}


			/// <summary>
			/// Gets or sets whether this map frame should define its buffer
			/// region to be the same size as the client, or three times larger.
			/// </summary>
			[Serialize("ExtendBuffer")]
			property bool ExtendBuffer
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the height
			/// </summary>
			property int Height
			{
				int get();
				void set(int value);
			}



			/// <summary>
			/// Gets or sets whether this map frame is currently in the process of redrawing the
			/// stencils after a pan opperation.  Drawing should not take place if this is true.
			/// </summary>
			property bool IsPanning
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}


			/// <summary>
			/// If a BackBuffer.Extents exists, this will enlarge those extents to match the aspect ratio
			/// of the pixel view.  If one doesn't exist, the _mapFrame.Extents will be used instead.
			/// </summary>
			/// <returns>Boolean, true if the aspect was able to be set.  False otherwise.</returns>
		protected:
			void ResetAspectRatio();

			/// <summary>
			/// When the control is being resized, the view needs to change in order to preserve the aspect ratio,
			/// even though we want to use the exact same extents.
			/// </summary>
		public:
			virtual void ParentResize() sealed;


			/// <summary>
			/// Gets or sets the layers
			/// </summary>
			[Serialize("Layers")]
			property IMapLayerCollection ^Layers
			{
				virtual IMapLayerCollection ^get() sealed new;
				virtual void set(IMapLayerCollection ^value) sealed new;
			}




			/// <summary>
			/// gets or sets the rectangle in pixel coordinates that will be drawn to the entire screen.
			/// </summary>
			property System::Drawing::Rectangle ^View
			{
				virtual System::Drawing::Rectangle ^get() sealed;
				virtual void set(System::Drawing::Rectangle ^value) sealed;
			}

			/// <summary>
			/// The view extents describes the central, viewable portion of the frame, which is 1/3 the width and height of the whole frame
			/// </summary>
			property Geometries::Envelope ^ViewExtents
			{
				virtual Geometries::Envelope ^get() override;
			}

			/// <summary>
			/// Gets or sets the width in pixels for this map frame.
			/// </summary>
			property int Width
			{
				int get();
				void set(int value);
			}


			#pragma endregion

			#pragma region Protected Methods



			/// <summary>
			/// Draws from the buffer.
			/// </summary>
			/// <param name="pe"></param>
			virtual void Draw(PaintEventArgs ^pe) sealed;




			///// <summary>
			///// Clean up any resources being used.
			///// </summary>
			///// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			//protected void Dispose(bool disposing)
			//{
			//    if (disposing && (components != null))
			//    {
			//        components.Dispose();
			//    }
			//    base.Dispose(disposing);
			//}



			/// <summary>
			/// Fires the ScreenUpdated event
			/// </summary>
		protected:
			virtual void OnScreenUpdated();

			/// <summary>
			/// Firest the FinsihedRefresh event
			/// </summary>
			virtual void OnFinishedRefresh();


			/// <summary>
			/// Unlike PixelToProj, which works relative to the client control,
			/// BufferToProj takes a pixel coordinate on the buffer and 
			/// converts it to geographic coordinates.
			/// </summary>
			/// <param name="position">A System.Drawing.Point describing the pixel position on the back buffer</param>
			/// <returns>An ICoordinate describing the geographic position</returns>
		public:
			virtual Coordinate ^BufferToProj(System::Drawing::Point ^position) sealed;

			/// <summary>
			/// This projects a rectangle relative to the buffer into and IEnvelope in geographic coordinates.
			/// </summary>
			/// <param name="rect">A System.Drawing.Rectangle</param>
			/// <returns>An IEnvelope interface</returns>
			virtual Geometries::Envelope ^BufferToProj(System::Drawing::Rectangle ^rect) sealed;


			///// <summary>
			///// Converts a single point location into an equivalent geographic coordinate
			///// </summary>
			///// <param name="position">The location relative to the mapframe cached bitmap</param>
			///// <returns>The geogrpahic ICoordinate interface</returns>

		public:
			virtual Coordinate ^ PixelToProj(System::Drawing::Point position);



			///// <summary>
			///// Converts a rectangle in pixel coordinates relative to the map control into
			///// a geographic envelope.
			///// </summary>
			///// <param name="rect">The rectangle to convert</param>
			///// <returns>An IEnvelope interface</returns>
		public:
			virtual Geometries::Envelope ^PixelToProj(System::Drawing::Rectangle ^rect);



			/// <summary>
			/// Converts a single geographic location into the equivalent point on the 
			/// screen relative to the top left corner of the map.
			/// </summary>
			/// <param name="location">The geographic position to transform</param>
			/// <returns>A System.Drawing.Point with the new location.</returns>
			virtual System::Drawing::Point ^ProjToBuffer(Coordinate ^location) sealed;

			/// <summary>
			/// Converts a single geographic envelope into an equivalent Rectangle
			/// as it would be drawn on the screen.
			/// </summary>
			/// <param name="env">The geographic IEnvelope</param>
			/// <returns>A System.Drawing.Rectangle</returns>
			virtual System::Drawing::Rectangle ^ProjToBuffer(Geometries::Envelope ^env) sealed;



			//.h file code:

			///// <summary>
			///// Converts a single geographic location into the equivalent point on the 
			///// screen relative to the top left corner of the map.
			///// </summary>
			///// <param name="location">The geographic position to transform</param>
			///// <returns>A System.Drawing.Point with the new location.</returns>
		public:
			System::Drawing::Point ^ProjToPixel(Coordinate ^location);




			///// <summary>
			///// Converts a single geographic envelope into an equivalent Rectangle
			///// as it would be drawn on the screen.
			///// </summary>
			///// <param name="env">The geographic IEnvelope</param>
			///// <returns>A System.Drawing.Rectangle</returns>
			//public Rectangle ProjToPixel(IEnvelope env)
			//{
			//    ICoordinate tl = new Coordinate(env.Minimum.X, env.Maximum.Y);
			//    ICoordinate br = new Coordinate(env.Maximum.X, env.Minimum.Y);
			//    System.Drawing.Point topLeft = ProjToPixel(tl);
			//    System.Drawing.Point bottomRight = ProjToPixel(br);
			//    return new Rectangle(topLeft.X, topLeft.Y, bottomRight.X - topLeft.X, bottomRight.Y - topLeft.Y);
			//}

			/// <summary>
			/// This will cause an invalidation for each layer.  The actual rectangle to re-draw is not specified
			/// here, but rather this simply indicates that some re-calculation is necessary.
			/// </summary>
			virtual void InvalidateLayers() sealed;



			/// <summary>
			/// Gets or sets the buffered image.  Mess with this at your own risk.
			/// </summary>
			property Image ^BufferImage
			{
				virtual Image ^get() sealed;
				virtual void set(Image ^value) sealed;

			}

			/// <summary>
			/// Gets or sets the client rectangle
			/// </summary>
			property System::Drawing::Rectangle ^ClientRectangle
			{
				virtual System::Drawing::Rectangle ^get() sealed;
			}

			/// <summary>
			/// Gets or sets the ImageRectangle for drawing the buffer
			/// </summary>
			property System::Drawing::Rectangle ^ImageRectangle
			{
				virtual System::Drawing::Rectangle ^get();
			}



			///// <summary> 
			/////  ______________________
			///// |      |  North |      |
			///// |      |--------|      |
			///// | West | Center | East |
			///// |      |--------|      |
			///// |      |  South |      |
			/////  ----------------------
			///// </summary>
			///// <param name="zone"></param>
			///// <returns></returns>
			//public Rectangle GetZoneBounds(Zones zone)
			//{
			//    switch (zone)
			//    {
			//        case Zones.Center: _centerZone = _view; return _view;
			//        case Zones.North: return new Rectangle(_centerZone.X, 0, _centerZone.Width, _centerZone.Y);
			//        case Zones.South: return new Rectangle(_centerZone.X, _centerZone.Bottom, _centerZone.Width, ClientRectangle.Height - _centerZone.Bottom);
			//        case Zones.East: return new Rectangle(_centerZone.Right, 0, Right - _centerZone.Right, ClientRectangle.Height);
			//        case Zones.West: return new Rectangle(0, 0, _centerZone.X, ClientRectangle.Height);
			//        default: return _view;

			//    }
			//}

			///// <summary>
			///// Advances the zone to the next zone.
			///// </summary>
			///// <returns></returns>
			//Zones NextZone()
			//{
			//    return (Zones)((((int)_zone) + 1) % 5);
			//}



			/// <summary>
			/// Gets or sets the parent control for this map frame.
			/// </summary>
			property Control ^Parent
			{
				virtual Control ^get() sealed new;
				virtual void set(Control ^value) sealed new;
			}

			/// <summary>
			/// The right in client rectangle coordinates
			/// </summary>
			property int Right
			{
				int get();
			}

			/// <summary>
			/// The bottom (or height) of this client rectangle
			/// </summary>
			property int Bottom
			{
				int get();
			}


			/// <summary>
			/// Wires each of the layer events that the MapFrame should be listening to.
			/// </summary>
			/// <param name="collection"></param>
		protected:
			virtual void Handle_Layer_Events(ILayerCollection ^collection) override;

			/// <summary>
			/// Modifies the ZoomToLayer behavior to account for the possiblity of an expanded
			/// MapFrame.
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			virtual void Layer_ZoomToLayer(Object ^sender, EnvelopeArgs ^e) override;

		private:
			void GlcLayerVisibleChanged(Object ^sender, EventArgs ^e);

			void GlcLayerMembersChanged(Object ^sender, EventArgs ^e);

			void GlcLayerAdded(Object ^sender, LayerEventArgs ^e);

			/// <summary>
			/// Unwires events from the layer collection
			/// </summary>
			/// <param name="collection"></param>
		protected:
			virtual void Ignore_Layer_Events(ILayerCollection ^collection) override;

			/// <summary>
			/// When any region for the stencil of any layers is changed, we should update the
			/// image that we have in that region.  This activity will be suspended in the 
			/// case of a large scale update for all the layers until they have all updated.
			/// </summary>
		private:
			void GeoLayerBufferChanged(Object ^sender, ClipArgs ^e);

			/// <summary>
			/// Fires the BufferChanged event.  This is fired even if the new content is not currently
			/// in the view rectangle.
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
		protected:
			void OnBufferChanged(Object ^sender, ClipArgs ^e);



			#pragma endregion


		};
	}
}
