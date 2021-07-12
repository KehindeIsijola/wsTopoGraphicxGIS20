#pragma once

#include "IMap.h"
#include "../MapTools/IMapFunction.h"
#include "../MapTools/GeoMouseArgs.h"
#include "../MapTools/PanFunction.h"
#include "../MapTools/ZoomFunction.h"
#include "../MapTools/SelectFunction.h"
#include "../MapTools/ClickZoomFunction.h"
#include "../MapTools/LabelSelectFunction.h"
#include "../MapTools/IdentifyFunction.h"
//#include "../Drawing/IMapFrame.h"
#include "../Drawing/MapFrame.h"
#include "../Drawing/Vectors/ClipArgs.h"
#include "../Drawing/Vectors/MapPointLayer.h"
#include "../Drawing/IMapLayerCollection.h"
#include "../Drawing/MapDrawArgs.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Layouts/LayoutEnums.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Drawing/Images/ImageLayer.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Data/DataSet.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Envelope.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Layouts/LayoutEnums.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Main/IProgHandler.h"

#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Components/IBasicMap.h"
using namespace TopoGraphicxGIS::CDMapper;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class GeoMouseArgs; } }
//namespace TopoGraphicxGIS { namespace Map { ref class IMapFrame; } }
//namespace TopoGraphicxGIS { namespace Map { ref class IMapFunction; } }
namespace TopoGraphicxGIS { namespace Map { ref class ClipArgs; } }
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/25/2008 9:37:01 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Imaging;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Map;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
//using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Map
	{
		/// <summary>
		/// A Map Component that can be dropped on a form
		/// </summary>
		[ToolboxBitmap(R"(Map2D.ico)")]
		public ref class MapControl : UserControl/*, IMap*/
		{
			#pragma region Events

			/// <summary>
			/// Occurs after the map refreshes the image
			/// </summary>
		public:
			/*virtual*/ event EventHandler ^FinishedRefresh;

			/// <summary>
			/// Occurs after a resize event
			/// </summary>
			 /*virtual*/ event EventHandler ^Resized;

			/// <summary>
			/// Public event advertising the mouse movement
			/// </summary>
			event EventHandler<GeoMouseArgs^> ^GeoMouseMove;

			/// <summary>
			/// Occurs when the selection changes on this layer.
			/// </summary>
			/*virtual*/ event EventHandler<FeatureLayerSelectionEventArgs^> ^SelectionChanging;

			/// <summary>
			/// Occurs after the selection has changed for all the layers
			/// </summary>
			/*virtual*/ event EventHandler ^SelectionChanged;


			#pragma endregion

			#pragma region Private Variables


		private:
			MapFrame ^_geoMapFrame;

			//private Timer _resizeTimer;  
			bool _resizing = false;
			Legend ^_legend;
			bool _collisionDetection = false;
			Dictionary<String^, IMapFunction^> ^_basicFunctions;
			IProgressHandler ^_progressHandler;
			ToolModes ^_geoToolMode;
			bool _collectAfterDraw = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of a map component that can be dropped on a form.
			/// </summary>
		public:
			virtual ~MapControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!MapControl()
			{
				this->DisposeObject(false);
			}

		public:
			MapControl();

			/// <summary>
			/// Handles the resizing in the case where the map uses docking, and therefore
			/// needs to be updated whenever the form changes size.
			/// </summary>
			/// <param name="e"></param>
		protected:
			/*virtual*/ void OnLoad(EventArgs ^e) override;


		private:
			void ParentForm_ResizeEnd(Object ^sender, EventArgs ^e);


			void Configure();

			void GeoMapFrameItemChanged(Object ^sender, EventArgs ^e);

			void GeoMapFrameUpdateMap(Object ^sender, EventArgs ^e);

			void GeoMapFrameScreenUpdated(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region Methods



			/// <summary>
			/// Removes any members from existing in the selected state
			/// </summary>
		public:
			bool /*virtual*/ ClearSelection(Envelope ^affectedArea);

			/// <summary>
			/// Adds any members found in the specified region to the selected state as long as SelectionEnabled is set to true.
			/// </summary>
			/// <param name="tolerant">The geographic region where selection occurs</param>
			/// <param name="mode">The selection mode</param>
			/// <param name="affectedArea">The envelope affected area</param>
			/// <returns>Boolean, true if any members were added to the selection</returns>
			bool /*virtual*/ Select(Envelope tolerant, Envelope strict, SelectionModes mode, /*[System::Runtime::InteropServices::Out]*/ Envelope ^affectedArea);

			/// <summary>
			/// Inverts the selected state of any members in the specified region.
			/// </summary>
			/// <param name="region">The geographic region to invert the selected state of members</param>
			/// <param name="mode">The selection mode determining how to test for intersection</param>
			/// <param name="affectedArea">The geographic region encapsulating the changed members</param>
			/// <returns>boolean, true if members were changed by the selection process.</returns>
			bool /*virtual*/ InvertSelection(Envelope tolerant, Envelope strict, SelectionModes mode, /*[System::Runtime::InteropServices::Out]*/ Envelope ^affectedArea);

			/// <summary>
			/// Adds any members found in the specified region to the selected state as long as SelectionEnabled is set to true.
			/// </summary>
			/// <param name="tolerant">The geographic region where selection occurs</param>
			/// <param name="mode">The selection mode</param>
			/// <param name="affectedArea">The envelope affected area</param>
			/// <returns>Boolean, true if any members were added to the selection</returns>
			bool /*virtual*/ UnSelect(Envelope tolerant, Envelope strict, SelectionModes mode, /*[System::Runtime::InteropServices::Out]*/ Envelope ^affectedArea);

			/// <summary>
			/// Opens a new layer and automatically adds it to the map.
			/// </summary>
			/*virtual*/ void OpenLayer();

			/// <summary>
			/// Instead of using the usual buffers, this bypasses any buffering and instructs the layers
			/// to draw directly to the specified target rectangle on the graphics object.  This is useful
			/// for doing vector drawing on much larger pages.  The result will be centered in the
			/// specified target rectangle bounds.
			/// </summary>
			/// <param name="device">The graphics device to print to</param>
			/// <param name="targetRectangle">the rectangle where the map content should be drawn.</param>
			void Print(Graphics ^device, System::Drawing::Rectangle ^targetRectangle);

			/// <summary>
			/// Instead of using the usual buffers, this bypasses any buffering and instructs the layers
			/// to draw directly to the specified target rectangle on the graphics object.  This is useful
			/// for doing vector drawing on much larger pages.  The result will be centered in the
			/// specified target rectangle bounds.
			/// </summary>
			/// <param name="device">The graphics device to print to</param>
			/// <param name="targetRectangle">the rectangle where the map content should be drawn.</param>
			/// <param name="targetEnvelope">the extents to print in the target rectangle</param>
			void Print(Graphics ^device, System::Drawing::Rectangle ^targetRectangle, Envelope ^targetEnvelope);

			/// <summary>
			/// This can be called any time, and is currently being used to capture
			/// the end of a resize event when the actual data should be updated.
			/// </summary>
			/*virtual*/ void ResetBuffer();

			/// <summary>
			/// I think this is temporary
			/// </summary>
			/*virtual*/ void SaveLayer();

			/// <summary>
			/// Instructs the map to change the perspective to include the entire drawing content, and
			/// in the case of 3D maps, changes the perspective to look from directly overhead.
			/// </summary>
			/*virtual*/ void ZoomToMaxExtent();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets a boolean indicating whether or not the sel
			/// </summary>
			property bool SelectionEnabled
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean that indicates whether the Garbage collector should collect after drawing.
			/// This can be disabled for fast-action panning, but should normally be enabled.
			/// </summary>
			property bool CollectAfterDraw
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the dictionary of tools built into this project
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Dictionary<String^, IMapFunction^> ^MapTools
			{
				virtual Dictionary<String^, IMapFunction^> ^get() sealed;
				virtual void set(Dictionary<String^, IMapFunction^> ^value) sealed;
			}


			/// <summary>
			/// Gets or sets the current tool mode.  This rapidly enables or disables specific tools to give
			/// a combination of functionality.  Selecting None will disable all the tools, which can be
			/// enabled manually by enabling the specific tool in the GeoTools dictionary.
			/// </summary>
			property ToolModes ^CursorMode
			{
				ToolModes ^get();
				void set(ToolModes ^value);
			}

			/// <summary>
			/// Gets or sets the back buffer.  The back buffer should be in Format32bbpArgb bitmap.
			/// If it is not, then the image on the back buffer will be copied from the supplied image.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Image ^BufferedImage
			{
				virtual Image ^get();
				void set(Image ^value);
			}

			/// <summary>
			/// If this is true, then point layers in the map will only draw points that are 
			/// more than 50% revealed.  This should increase drawing speed for layers that have
			/// a large number of points.
			/// </summary>
			property bool CollisionDetection
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}


			/// <summary>
			/// Gets the geographic bounds of all of the different data layers currently visible on the map.
			/// </summary>
			[Category("Bounds"), Description("Gets the geographic bounds of all of the different data layers currently visible on the map."), Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Envelope ^Envelope
			{
				virtual Geometries::Envelope ^get();
			}

			/// <summary>
			/// Gets or sets the geographic extents to show in the view.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Geometries::Envelope ^Extents
			{
				virtual Geometries::Envelope ^get();
				virtual void set(Geometries::Envelope ^value);
			}

			/// <summary>
			/// Gets or sets a boolean that indicates whether or not
			/// the drawing layers should cache off-screen data to
			/// the buffer.  Panning will be much more elegant,
			/// but zooming, selecting and resizing will take a 
			/// performance penalty.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets a boolean that indicates whether or not zooming will also retrieve content immediately around the map so that panning pulls new content onto the screen.")]
			property bool ExtendBuffer
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the MapFrame that should be displayed in this map.
			/// </summary>
			[Serialize("MapFrame"), Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property MapFrame ^Mapframe
			{
				virtual MapFrame ^get() sealed;
				virtual void set(MapFrame ^value) sealed;
			}
			/// <summary>
			/// Handles removing event handlers for the map frame
			/// </summary>
			/// <param name="mapFrame"></param>
		protected:
			virtual void OnExcludeMapFrame(IMapFrame ^mapFrame);

			/// <summary>
			/// Handles adding new event handlers to the map frame
			/// </summary>
			/// <param name="mapFrame"></param>
			virtual void OnIncludeMapFrame(IMapFrame ^mapFrame);

		private:
			void _geoMapFrame_SelectionChanged(Object ^sender, EventArgs ^e);

			void _geoMapFrame_SelectionChanging(Object ^sender, FeatureLayerSelectionEventArgs ^e);

			/// <summary>
			/// Occurs when the selection is changed
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
		protected:
			virtual void OnSelectionChanging(Object ^sender, FeatureLayerSelectionEventArgs ^e);

			/// <summary>
			/// Occurs after the selection is updated on all the layers
			/// </summary>
			virtual void OnSelectionChanged();

		private:
			void _geoMapFrame_BufferChanged(Object ^sender, ClipArgs ^e);




			/// <summary>
			/// Gets or sets the collection of layers
			/// </summary>
		public:
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IMapLayerCollection ^Layers
			{
				virtual IMapLayerCollection ^get() sealed;
			}

			/// <summary>
			/// Gets or sets the legend to use when showing the layers from this map
			/// </summary>
			property ILegend ^Legend
			{
				virtual ILegend ^get();
				virtual void set(ILegend ^value);
			}


			property IFrame ^IBasicMap_MapFrame
			{
				virtual IFrame ^get() sealed /*= IBasicMap::MapFrame::get*/;
			}

			/// <summary>
			/// Gets or sets the progress handler for this component.
			/// </summary>
			property IProgressHandler ^ProgressHandler
			{
				virtual IProgressHandler ^get() sealed;
				virtual void set(IProgressHandler ^value) sealed;
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Occurs when this control tries to paint the background.
			/// </summary>
			/// <param name="e"></param>
		protected:
			/*virtual*/ void OnPaintBackground(PaintEventArgs ^e) override;

			/// <summary>
			/// Perform custom drawing
			/// </summary>
			/// <param name="e"></param>
			/*virtual*/ void OnPaint(PaintEventArgs ^e) override;

			/// <summary>
			/// Captures an image of whatever the contents of the back buffer would be at the size of the screen.
			/// </summary>
			/// <returns></returns>
		public:
			Bitmap ^SnapShot();

			/// <summary>
			/// Creates a snapshot that is scaled to fit to a bitmap of the specified width.
			/// </summary>
			/// <param name="width">The width of the desired bitmap</param>
			/// <returns>A bitmap with the specified width</returns>
			Bitmap ^SnapShot(int width);


			/// <summary>
			/// Fires the DoMouseDoubleClick method on the ActiveTools
			/// </summary>
			/// <param name="e"></param>
		protected:
			/*virtual*/ void OnMouseDoubleClick(MouseEventArgs ^e) override;

			/// <summary>
			/// Fires the OnMouseDown event on the Active Tools
			/// </summary>
			/// <param name="e"></param>
			/*virtual*/ void OnMouseDown(MouseEventArgs ^e) override;

			/// <summary>
			/// Fires the OnMouseUp event on the Active Tools
			/// </summary>
			/// <param name="e"></param>
			/*virtual*/ void OnMouseUp(MouseEventArgs ^e) override;

			/// <summary>
			/// Fires the OnResized event on the Active Tools
			/// </summary>
			/*virtual*/ void OnResized();

			/// <summary>
			/// Fires the OnMouseMove event on the Active Tools
			/// </summary>
			/// <param name="e"></param>
			/*virtual*/ void OnMouseMove(MouseEventArgs ^e) override;

			/// <summary>
			/// Fires the OnMouseWheel event for the active tools
			/// </summary>
			/// <param name="e"></param>
			/*virtual*/ void OnMouseWheel(MouseEventArgs ^e) override;


			/// <summary>
			/// Instructs the map to update the specified clipRectangle by drawing it to the back buffer.
			/// </summary>
			/// <param name="clipRectangle"></param>
		public:
			/*virtual*/ void RefreshMap(System::Drawing::Rectangle ^clipRectangle);

			/// <summary>
			///
			/// </summary>
			/// <param name="e"></param>
		protected:
			/*virtual*/ void OnFinishedRefresh(EventArgs ^e);


			/// <summary>
			/// Converts a single point location into an equivalent geographic coordinate
			/// </summary>
			/// <param name="position">The client coordiante relative to the map control</param>
			/// <returns>The geogrpahic ICoordinate interface</returns>
		public:
			/*virtual*/ Coordinate ^PixelToProj(System::Drawing::Point  position);

			/// <summary>
			/// Converts a rectangle in pixel coordinates relative to the map control into
			/// a geographic envelope.
			/// </summary>
			/// <param name="rect">The rectangle to convert</param>
			/// <returns>An IEnvelope interface</returns>
			/*virtual*/ Geometries::Envelope ^PixelToProj(System::Drawing::Rectangle ^rect);

			/// <summary>
			/// Converts a single geographic location into the equivalent point on the 
			/// screen relative to the top left corner of the map.
			/// </summary>
			/// <param name="location">The geographic position to transform</param>
			/// <returns>A System.Drawing.Point with the new location.</returns>
			/*virtual*/ System::Drawing::Point ^ProjToPixel(Coordinate ^location);

			/// <summary>
			/// Converts a single geographic envelope into an equivalent Rectangle
			/// as it would be drawn on the screen.
			/// </summary>
			/// <param name="env">The geographic IEnvelope</param>
			/// <returns>A System.Drawing.Rectangle</returns>
			/*virtual*/ System::Drawing::Rectangle ^ProjToPixel(Geometries::Envelope ^env);

			/// <summary>
			/// Zooms in one notch, so that the scale becomes larger and the features become larger.
			/// </summary>
			/*virtual*/ void ZoomIn() /*sealed*/;

			/// <summary>
			/// Zooms out one notch so that the scale becomes smaller and the features become smaller.
			/// </summary>
			/*virtual*/ void ZoomOut() /*sealed*/;


			/// <summary>
			/// 
			/// </summary>
			/// <param name="e"></param>
		protected:
			/*virtual*/ void OnResize(EventArgs ^e) override;

			#pragma endregion


			/// <summary> 
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer ^components = nullptr;

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			#pragma endregion
		};
	}
}
