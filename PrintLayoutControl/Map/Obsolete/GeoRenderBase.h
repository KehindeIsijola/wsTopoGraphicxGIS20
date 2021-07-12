#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeoMap { ref class GeoDrawVerifyArgs; } }
namespace TopoGraphicxGIS { namespace GeoMap { ref class GeoDrawCompletedArgs; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/1/2008 1:25:22 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeoMap
	{


		/// <summary>
		/// GeoRenderBase is a base for anything that can be drawn to the map, not necessarilly just a layer, 
		/// though layers represent one instance of a render base.
		/// </summary>
		public ref class GeoRenderBase : Component
		{
			#pragma region Events

			/// <summary>
			/// Occurs immediately before the drawing event.  Setting the cancel parameter to false will
			/// force the drawing to exit without actually rendering the contents.
			/// </summary>
		public:
			event EventHandler<GeoDrawVerifyArgs^> ^BeforeDrawing;

			/// <summary>
			/// Occurs after the drawing is complete
			/// </summary>
			event EventHandler<MapDrawArgs^> ^DrawingCompleted;

			/// <summary>
			/// Occurs whenever the geographic bounds for this renderable object have changed
			/// </summary>
			event EventHandler<EnvelopeArgs^> ^EnvelopeChanged;

			/// <summary>
			/// Occurs when the data has been loaded into the model after the first drawing method
			/// </summary>
			event EventHandler<MapDrawArgs^> ^Inititialized;

			/// <summary>
			/// Occurs when an outside request is sent to invalidate this object
			/// </summary>
			event EventHandler ^Invalidated;

			/// <summary>
			/// Occurs immediately after the visible parameter has been adjusted.
			/// </summary>
			event EventHandler ^VisibleChanged;



			#pragma endregion

			#pragma region Private Variables

		private:
			IEnvelope ^_envelope;
			bool _isInitialized = false;
			bool _isVisible = false;
			int _numStages = 1;
			int _currentStage = 0;
			int _numChuncks = 1;
			List<Image^> ^_stencils; // stencils are like a cache of the images.
			TimeSpan _geometryTime;
			TimeSpan _conversionTime;
			TimeSpan _drawingTime;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeoRenderBase
			/// </summary>
		public:
			virtual ~GeoRenderBase()
			{
				this->DisposeObject(true);
			}

		private protected:
			!GeoRenderBase()
			{
				this->DisposeObject(false);
			}

		public:
			GeoRenderBase();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// This method does not purge the existing stencils, but rather flushes content by overwriting
			/// existing content with the transparent color, but only for the specified rectangle.
			/// </summary>
			/// <param name="rect">The rectangle to clear</param>
			virtual void Clear(Rectangle ^rect);

			/// <summary>
			/// This can be overridden, but should not be.  Instead override OnDraw so that
			/// the standard checks on visibility can be performed.
			/// </summary>
			/// <param name="args">A DrawingArgs class.  This is used so that this method
			/// can also be called asynchronously, or be easilly updated later.</param>
			virtual void Draw2D(MapDrawArgs ^args);

			/// <summary>
			/// Instructs the stencil to copy the current information based on the dX and dY values
			/// that are passed in.
			/// </summary>
			/// <param name="dX"></param>
			/// <param name="dY"></param>
			virtual void Pan(int dX, int dY);

			/// <summary>
			/// 
			/// </summary>
			property TimeSpan GeometryTime
			{
				TimeSpan get();
			protected:
				void set(TimeSpan value);
			}

			/// <summary>
			/// 
			/// </summary>
			property TimeSpan DrawingTime
			{
				TimeSpan get();
			protected:
				void set(TimeSpan value);
			}

			/// <summary>
			/// 
			/// </summary>
			property TimeSpan ConversionTime
			{
				TimeSpan get();
			protected:
				void set(TimeSpan value);
			}

			/// <summary>
			/// This handles the initialization where structures are created
			/// </summary>
			virtual void Initialize(MapDrawArgs ^args);

			/// <summary>
			/// Invalidates the drawing methods
			/// </summary>
			virtual void Invalidate();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Designer variable
			/// </summary>
		protected:
			System::ComponentModel::IContainer ^components = nullptr; // the members to be contained

			/// <summary>
			/// Gets the current stage
			/// </summary>
		public:
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property int CurrentStage
			{
				virtual int get();
			protected:
				virtual void set(int value);
			}



			/// <summary>
			/// Obtains an IEnvelope in world coordinates that contains this object
			/// </summary>
			/// <returns></returns>
			[Category("General"), Description("Obtains an IEnvelope that contains this object")]
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get();
			protected:
				virtual void set(IEnvelope ^value);
			}

			/// <summary>
			/// Gets whether or not the unmanaged drawing structures have been created for this item
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsInitialized
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// If this is false, then the drawing function will not render anything.
			/// Warning!  This will also prevent any execution of calculations that take place
			/// as part of the drawing methods and will also abort the drawing methods of any
			/// sub-members to this IRenderable.
			/// </summary>
			[Category("General"), Description("Gets or sets whether or not this object will be drawn or painted.")]
			property bool IsVisible
			{
				virtual bool get();
				virtual void set(bool value);
			}



			/// <summary>
			/// Gets the number of stage for this object.  If each layer were considered to be drawn on a transparent stensil,
			/// then a layer with multiple stages can be thought of as having several separate stensils.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property int NumStages
			{
				virtual int get();
			protected:
				virtual void set(int value);
			}

			/// <summary>
			/// Gets the number of chunks.
			/// </summary>
			property int NumChunks
			{
				virtual int get();
			protected:
				virtual void set(int value);
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary> 
			/// Clean up any resources being used.
			/// Part of the Component Model for a Component.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the event that occurs before drawing to a directX map
			/// </summary>
			/// <param name="e">The BeforeDrawingArgs parameter with information about the drawing</param>
			/// <returns>Boolean, that if true should cancel the draw event.</returns>
		protected:
			virtual bool OnBeforeDrawing(GeoDrawVerifyArgs ^e);


			/// <summary>
			/// Fires the EnvelopeChanged event.
			/// </summary>
			/// <param name="e">The EnvelopeArgs specifying the envelope</param>
			virtual void OnEnvelopeChanged(EnvelopeArgs ^e);



			/// <summary>
			/// This will be called once for each part.  If there is only one part, then this will still be called for 
			/// the first part.  The OnDraw method is called once, regardless of the number of parts.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnDraw(MapDrawArgs ^e);



			/// <summary>
			/// Fires an event when we are done with the drawing code, whether the drawing was successful, cancelled, or threw an exception.
			/// </summary>
			/// <param name="e">A DrawingCompletedArgs parameter containing information about the drawing</param>
			virtual void OnDrawingCompleted(GeoDrawCompletedArgs ^e);

			/// <summary>
			/// Fires the Initialized event
			/// </summary>
			/// <param name="e">An EventArgs parameter</param>
			virtual void OnInitialize(MapDrawArgs ^e);

			/// <summary>
			/// Fires the Invalidated event
			/// </summary>
			/// <param name="e">An EventArgs parameter</param>
			virtual void OnInvalidate(EventArgs ^e);

			/// <summary>
			/// Fires the Visible Changed event
			/// </summary>
			/// <param name="e">An EventArgs parameter</param>
			virtual void OnVisibleChanged(EventArgs ^e);

			#pragma endregion

		};
	}
}
