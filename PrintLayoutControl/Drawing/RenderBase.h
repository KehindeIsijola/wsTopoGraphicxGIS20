#pragma once

#include "IRenderable.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class EnvelopeArgs; } }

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
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// RenderBase is a base for anything that can be drawn to the map, not necessarilly just a layer, 
		/// though layers represent one instance of a render base.
		/// </summary>
		[ToolboxItem(false)]
		public ref class RenderBase : Component, IRenderable
		{
			#pragma region Events




			/// <summary>
			/// Occurs whenever the geographic bounds for this renderable object have changed
			/// </summary>
		public:
			virtual event EventHandler<EnvelopeArgs^> ^EnvelopeChanged;

			/// <summary>
			/// Occurs when an outside request is sent to invalidate this object
			/// </summary>
			virtual event EventHandler ^Invalidated;

			/// <summary>
			/// Occurs immediately after the visible parameter has been adjusted.
			/// </summary>
			virtual event EventHandler ^VisibleChanged;



			#pragma endregion

			#pragma region Private Variables

		private:
			IEnvelope ^_envelope;
			bool _isInitialized = false;
			bool _isVisible = false;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of RenderBase
			/// </summary>
		public:
			virtual ~RenderBase()
			{
				this->DisposeObject(true);
			}

		private protected:
			!RenderBase()
			{
				this->DisposeObject(false);
			}

		public:
			RenderBase();

			#pragma endregion

			#pragma region Methods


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
			initonly IContainer ^components; // the members to be contained



			/// <summary>
			/// Obtains an IEnvelope in world coordinates that contains this object
			/// </summary>
			/// <returns></returns>
		public:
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
			protected:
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
			/// Fires the EnvelopeChanged event.
			/// </summary>
			/// <param name="sender">The object sender for this event (this)</param>
			/// <param name="e">The EnvelopeArgs specifying the envelope</param>
		protected:
			virtual void OnEnvelopeChanged(Object ^sender, EnvelopeArgs ^e);

			/// <summary>
			/// Fires the Invalidated event
			/// </summary>
			/// <param name="sender">The object sender (usually this)</param>
			/// <param name="e">An EventArgs parameter</param>
			virtual void OnInvalidate(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Fires the Visible Changed event
			/// </summary>
			/// <param name="sender">The object sender (usually this)</param>
			/// <param name="e">An EventArgs parameter</param>
			virtual void OnVisibleChanged(Object ^sender, EventArgs ^e);

			#pragma endregion

		};
	}
}
