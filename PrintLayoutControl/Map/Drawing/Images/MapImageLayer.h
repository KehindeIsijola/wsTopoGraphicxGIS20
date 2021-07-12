#pragma once

#include "IMapImageLayer.h"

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
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// GeoImageLayer
		/// </summary>
		public ref class MapImageLayer : ImageLayer, IMapImageLayer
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

			[Serialize("BaseImage", ConstructorArgumentIndex = 0)]
			IImageData ^_baseImage;

			Image ^_backBuffer; // draw to the back buffer, and swap to the stencil when done.
			Image ^_stencil; // draw features to the stencil
			IEnvelope ^_bufferExtent; // the geographic extent of the current buffer.
			Rectangle ^_drawingBounds = gcnew Rectangle(-32000, -32000, 64000, 64000);
			Rectangle ^_bufferRectangle;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeoImageLayer
			/// </summary>
		public:
			MapImageLayer(IImageData ^baseImage);

			/// <summary>
			/// Creates a new instance of a GeoImageLayer
			/// </summary>
			/// <param name="baseImage">The image to draw as a layer</param>
			/// <param name="container">The Layers collection that keeps track of the image layer</param>
			MapImageLayer(IImageData ^baseImage, ICollection<ILayer^> ^container);

		private:
			void Configure(IImageData ^baseImage);

			#pragma endregion

			#pragma region Methods

			///// <summary>
			///// Call StartDrawing before using this.
			///// </summary>
			///// <param name="rectangles">The rectangular region in pixels to clear.</param>
			///// <param name= "color">The color to use when clearing.  Specifying transparent
			///// will replace content with transparent pixels.</param>
			//public void Clear(List<Rectangle> rectangles, Color color)
			//{
			//    if (_backBuffer == null) return;
			//    Graphics g = Graphics.FromImage(_backBuffer);
			//    foreach (Rectangle r in rectangles)
			//    {
			//        if (r.IsEmpty == false)
			//        {
			//            g.Clip = new Region(r);
			//            g.Clear(color);
			//        }
			//    }
			//    g.Dispose();
			//}

			/// <summary>
			/// This will draw any features that intersect this region.  To specify the features
			/// directly, use OnDrawFeatures.  This will not clear existing buffer content.
			/// For that call Initialize instead.
			/// </summary>
			/// <param name="args">A GeoArgs clarifying the transformation from geographic to image space</param>
			/// <param name="regions">The geographic regions to draw</param>
			/// <returns>The list of rectangular areas that match the specified regions</returns>
		public:
			virtual void DrawRegions(MapArgs ^args, List<IEnvelope^> ^regions) sealed;



			///// <summary>
			///// Indicates that the drawing process has been finalized and swaps the back buffer
			///// to the front buffer.
			///// </summary>
			//public void FinishDrawing()
			//{
			//    OnFinishDrawing();
			//    if (_stencil != null && _stencil != _backBuffer) _stencil.Dispose();
			//    _stencil = _backBuffer;
			//}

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








			///// <summary>
			///// Copies any current content to the back buffer so that drawing should occur on the
			///// back buffer (instead of the fore-buffer).  Calling draw methods without
			///// calling this may cause exceptions.
			///// </summary>
			///// <param name="preserve">Boolean, true if the front buffer content should be copied to the back buffer 
			///// where drawing will be taking place.</param>
			//public void StartDrawing(bool preserve)
			//{
			//    Bitmap backBuffer = new Bitmap(BufferRectangle.Width, BufferRectangle.Height);
			//    if (Buffer != null)
			//    {
			//        if (Buffer.Width == backBuffer.Width && Buffer.Height == backBuffer.Height)
			//        {
			//            if (preserve)
			//            {
			//                Graphics g = Graphics.FromImage(backBuffer);
			//                g.DrawImageUnscaled(Buffer, 0, 0);
			//            }
			//        }
			//    }
			//    if (BackBuffer != null && BackBuffer != Buffer) BackBuffer.Dispose();
			//    BackBuffer = backBuffer;
			//    OnStartDrawing();
			//}





			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the back buffer that will be drawn to as part of the initialization process.
			/// </summary>
			property Image ^BackBuffer
			{
				Image ^get();
				void set(Image ^value);
			}

			/// <summary>
			/// Gets the current buffer.
			/// </summary>
			property Image ^Buffer
			{
				Image ^get();
				void set(Image ^value);
			}

			/// <summary>
			/// Gets or sets the geographic region represented by the buffer
			/// Calling Initialize will set this automatically.
			/// </summary>
			property IEnvelope ^BufferEnvelope
			{
				IEnvelope ^get();
				void set(IEnvelope ^value);
			}

			/// <summary>
			/// Gets or sets the rectangle in pixels to use as the back buffer.
			/// Calling Initialize will set this automatically.
			/// </summary>
			property Rectangle ^BufferRectangle
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}



			/// <summary>
			/// Gets or sets whether the image layer is initialized
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsInitialized
			{
				bool get() new;
				void set(bool value) new;
			}


			#pragma endregion

			#pragma region Protected Methods

			///// <summary> 
			///// Clean up any resources being used.
			///// Part of the Component Model for a Component.
			///// </summary>
			///// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			//protected override void Dispose(bool disposing)
			//{
			//    // The Subtypes of layers will simply override this one since they have to control the special instance of unmanaged variables
			//    if (disposing && (components != null))
			//    {
			//        components.Dispose();
			//    }
			//}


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



			///// <summary>
			///// In this scenario, we need to draw every single feature on this layer because the symbology
			///// changed, but at the same time, we can still use the previous buffer extent.  Since Initialize
			///// is really designed for pan/zoom style updates to multiple layers, OnBufferChanged is only
			///// fired when we have multiple chunks.  Therefore we will fire it at the end of this method.
			///// </summary>
			//protected override void OnItemChanged()
			//{
			//    if (_stencil == null) return;
			//    Rectangle bufferRect = new Rectangle(0, 0, _stencil.Width, _stencil.Height);
			//    MapArgs args = new MapArgs(bufferRect, BufferEnvelope);
			//    Initialize(args, new List<IEnvelope>() { BufferEnvelope });
			//    OnBufferChanged(new List<Rectangle>() { bufferRect });

			//    base.OnItemChanged(); // I'm not sure we need to propogate ItemChanged up to the map anymore.
			//}

			///// <summary>
			///// Occurs when a new drawing is started, but after the BackBuffer has been established.
			///// </summary>
			//protected virtual void OnStartDrawing()
			//{

			//}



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
			void DrawWindows(MapArgs ^args, List<IEnvelope^> ^regions, List<Rectangle^> ^clipRectangles);

			#pragma endregion



			#pragma region Obsolete or Unused

			//#region Events
			///// <summary>
			///// Occurs immediately before the drawing event.  Setting the cancel parameter to false will
			///// force the drawing to exit without actually rendering the contents.
			///// </summary>
			//public event EventHandler<GeoDrawVerifyArgs> BeforeDrawing;
			///// <summary>
			///// Occurs after the drawing is complete
			///// </summary>
			//public event EventHandler<GeoDrawArgs> DrawingCompleted;
			///// <summary>
			///// Occurs when the data has been loaded into the model after the first drawing method
			///// </summary>
			//public event EventHandler<GeoDrawArgs> Inititialized;
			//#endregion

			///// <summary>
			///// This can be overridden, but should not be.  Instead override OnDraw so that
			///// the standard checks on visibility can be performed.
			///// </summary>
			///// <param name="args">A DrawingArgs class.  This is used so that this method
			///// can also be called asynchronously, or be easilly updated later.</param>
			//public virtual void Draw2D(GeoDrawArgs args)
			//{
			//    try
			//    {
			//        if (_baseImage == null) return;
			//        if (base.IsVisible == false)
			//        {
			//            OnDrawingCompleted(new GeoDrawCompletedArgs(args, false));
			//            return;
			//        }
			//        if (OnBeforeDrawing(new GeoDrawVerifyArgs(args)) == true)
			//        {
			//            OnDrawingCompleted(new GeoDrawCompletedArgs(args, true));
			//            return;
			//        }

			//        for (int stage = 0; stage < _numStages; stage++)
			//        {
			//            args.GeoGraphics.Stage = stage;
			//            if (IsInitialized == false)
			//            {
			//                Initialize(args); // keep building if we haven't finished drawing to the stencil
			//            }
			//            OnDraw(args); // Draw whatever we have on the stencil
			//        }
			//        args.GeoGraphics.Stage = 0;
			//        OnDrawingCompleted(new GeoDrawCompletedArgs(args, false));

			//    }
			//    catch (Exception ex)
			//    {
			//        OnDrawingCompleted(new GeoDrawCompletedArgs(args, ex));
			//    }


			//}


			///// <summary>
			///// This handles the initialization where structures are created
			///// </summary>
			//public virtual void Initialize(GeoDrawArgs args)
			//{

			//    Graphics stencilDevice;
			//    if (_stencils == null) _stencils = new List<Image>();
			//    if (_stencils.Count > 0)
			//    {
			//        if (_stencils[0].Width != args.GeoGraphics.ClientRectangle.Width ||
			//            _stencils[0].Height != args.GeoGraphics.ClientRectangle.Height)
			//        {
			//            _stencils = new List<Image>();
			//        }
			//    }
			//    if (_stencils.Count == args.GeoGraphics.Stage)
			//    {
			//        Image bmp = new Bitmap(args.GeoGraphics.ClientRectangle.Width, args.GeoGraphics.ClientRectangle.Height);
			//        _stencils.Add(bmp);
			//    }
			//    if (args.GeoGraphics.Chunk == 0)
			//    {
			//        _stencils[args.GeoGraphics.Stage].Dispose();
			//        _stencils[args.GeoGraphics.Stage] = new Bitmap(args.GeoGraphics.ClientRectangle.Width, args.GeoGraphics.ClientRectangle.Height);
			//    }

			//    stencilDevice = Graphics.FromImage(_stencils[args.GeoGraphics.Stage]);

			//    //if (args.GeoGraphics.Chunk == 0)
			//    //{
			//    //    stencilDevice.FillRectangle(Brushes.White, args.ClipRectangle);
			//    //}

			//    // Any customize initialization that is layer specific will be drawn on the stencil.

			//    GeoDrawArgs newArgs = new GeoDrawArgs(stencilDevice, args.ClipRectangle, args.GeoGraphics);
			//    OnInitialize(newArgs);
			//    //_stencils[args.GeoGraphics.Stage].Save("C:\\stencil" + args.GeoGraphics.Stage.ToString() + ".bmp");
			//    stencilDevice.Dispose();

			//}

			///// <summary>
			///// Fires the event that occurs before drawing to a directX map
			///// </summary>
			///// <param name="e">The BeforeDrawingArgs parameter with information about the drawing</param>
			///// <returns>Boolean, that if true should cancel the draw event.</returns>
			//protected virtual bool OnBeforeDrawing(GeoDrawVerifyArgs e)
			//{
			//    // Regardless of what it is we are drawing, we can support the identical short-circuit code here.
			//    if (e.GeoGraphics.Envelope.Intersects(this.Envelope) == false)
			//    {
			//        e.Handled = true;
			//        return true;
			//    }

			//    if (BeforeDrawing == null) return false;
			//    BeforeDrawing(this, e);
			//    return e.Handled;
			//}





			///// <summary>
			///// This will be called once for each part.  If there is only one part, then this will still be called for 
			///// the first part.  The OnDraw method is called once, regardless of the number of parts.
			///// </summary>
			///// <param name="e"></param>
			//protected virtual void OnDraw(GeoDrawArgs e)
			//{
			//    // Bitmap bmp = _baseImage.GetBitmap(e.GeoGraphics.Envelope, e.ClipRectangle);
			//    // e.Graphics.DrawImageUnscaled(bmp, 0, 0);
			//    // Rectangle source = e.GeoGraphics.MapFrame.View;
			//    e.Graphics.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.NearestNeighbor;
			//    e.Graphics.DrawImage(_stencils[e.GeoGraphics.Stage], e.ClipRectangle, e.ClipRectangle, GraphicsUnit.Pixel);
			//    //e.Graphics.DrawRectangle(Pens.Red, e.ClipRectangle);
			//    //e.Graphics.DrawLine(Pens.Red, e.ClipRectangle.X, e.ClipRectangle.Y, e.ClipRectangle.X + e.ClipRectangle.Width, e.ClipRectangle.Y + e.ClipRectangle.Height);
			//    //e.Graphics.DrawLine(Pens.Red, e.ClipRectangle.X, e.ClipRectangle.Y + e.ClipRectangle.Height, e.ClipRectangle.X + e.ClipRectangle.Width, e.ClipRectangle.Y);
			//}



			///// <summary>
			///// Fires an event when we are done with the drawing code, whether the drawing was successful, cancelled, or threw an exception.
			///// </summary>
			///// <param name="e">A DrawingCompletedArgs parameter containing information about the drawing</param>
			//protected virtual void OnDrawingCompleted(GeoDrawCompletedArgs e)
			//{
			//    if (DrawingCompleted == null) return;
			//    DrawingCompleted(this, e);
			//}

			///// <summary>
			///// Fires the Initialized event
			///// </summary>
			///// <param name="e">An EventArgs parameter</param>
			//protected virtual void OnInitialize(GeoDrawArgs e)
			//{

			//    Bitmap bmp = _baseImage.GetBitmap(e.GeoGraphics.Envelope, e.ClipRectangle);
			//    //bmp.Save("C:\\IdahoTest.bmp");
			//    e.Graphics.DrawImage(bmp, e.ClipRectangle);

			//    if (Inititialized != null)
			//    {
			//        Inititialized(this, e);
			//    }

			//}


			///// <summary>
			///// Instructs the stencil to copy the current information based on the dX and dY values
			///// that are passed in.
			///// </summary>
			///// <param name="dX"></param>
			///// <param name="dY"></param>
			//public virtual void Pan(int dX, int dY)
			//{

			//    for (int I = 0; I < _stencils.Count; I++)
			//    {
			//        Image stencil = _stencils[I];
			//        Bitmap bmp = new Bitmap(stencil.Width, stencil.Height);

			//        Rectangle dest = new Rectangle(0, 0, bmp.Width, bmp.Height);
			//        dest.X += dX;
			//        if (dest.X < 0) dest.X = 0;
			//        dest.Y += dY;
			//        if (dest.Y < 0) dest.Y = 0;
			//        dest.Width = dest.Width - Math.Abs(dX);
			//        dest.Height = dest.Height - Math.Abs(dY);

			//        Rectangle source = new Rectangle(0, 0, bmp.Width, bmp.Height);
			//        source.X -= dX;
			//        if (source.X < 0) source.X = 0;
			//        source.Y -= dY;
			//        if (source.Y < 0) source.Y = 0;
			//        source.Width = source.Width - Math.Abs(dX);
			//        source.Height = source.Height - Math.Abs(dY);


			//        Graphics g = Graphics.FromImage(bmp);
			//        g.DrawImage(stencil, dest, source, GraphicsUnit.Pixel);
			//        g.Dispose();
			//        stencil.Dispose();
			//        _stencils[I] = bmp;
			//    }
			//}

			#pragma endregion
		};
	}
}
