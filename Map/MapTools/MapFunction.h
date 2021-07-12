#pragma once

#include "IMapFunction.h"
#include "../Components/Map.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class GeoMouseArgs; } }
namespace TopoGraphicxGIS { namespace Map { ref class Map; } }
namespace TopoGraphicxGIS { namespace Map { ref class MapDrawArgs; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/5/2008 2:12:37 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// Tool
		/// </summary>
		public ref class MapFunction : IMapFunction
		{
			#pragma region Events

			///// <summary>
			///// Occurs before drawing
			///// </summary>
			//public event EventHandler<GeoDrawVerifyArgs> BeforeDrawing;
			/// <summary>
			/// Occurs during a mouse down event
			/// </summary>
		public:
			event EventHandler<GeoMouseArgs^> ^MouseDown;
			/// <summary>
			/// Occurs during a mouse move event
			/// </summary>
			event EventHandler<GeoMouseArgs^> ^MouseMove;
			/// <summary>
			/// Occurs during a mouse up event
			/// </summary>
			event EventHandler<GeoMouseArgs^> ^MouseUp;
			/// <summary>
			/// Occurs during a mousewheel event
			/// </summary>
			event EventHandler<GeoMouseArgs^> ^MouseWheel;
			/// <summary>
			/// Occurs during a double click event
			/// </summary>
			event EventHandler<GeoMouseArgs^> ^MouseDoubleClick;
			/// <summary>
			/// Occurs during a key up event
			/// </summary>
			event EventHandler<KeyEventArgs^> ^KeyUp;


			#pragma endregion

			#pragma region Private Variables



		private:
			Image ^_buttonImage;
			Bitmap ^_cursorBitmap;
			bool _preventBackBuffer = false;
			IMap ^_map;
			bool _enabled = false;
			String ^_name;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Tool
			/// </summary>
		public:
			MapFunction();

			/// <summary>
			/// Combines the constructor with an automatic call to the init method.  If you use this constructor
			/// overload, then it is not necessary to also call the init method.  The init method is supported
			/// because constructors cannot be specified through an interface.
			/// </summary>
			/// <param name="inMap">Any valid IMap interface</param>
			MapFunction(Map ^inMap);


			#pragma endregion


			#pragma region Methods

			/// <summary>
			/// Cancels whatever drawing was being done by the tool and resets the cursor to an arrow.
			/// </summary>
			virtual void Cancel();


			/// <summary>
			/// This is the method that is called by the drawPanel.  The graphics coordinates are
			/// in pixels relative to the image being edited.
			/// </summary>
			virtual void Draw(MapDrawArgs ^args) sealed;

			/// <summary>
			/// Organizes the map that htis tool will work with.
			/// </summary>
			/// <param name="inMap"></param>
			virtual void Init(IMap ^inMap) sealed;

			/// <summary>
			/// Gets an available name given the base name.
			/// </summary>
			/// <param name="baseName"></param>
			/// <returns></returns>
			String ^GetAvailableName(String ^baseName);

			///// <summary>
			///// Fires the BeforeDrawing event and allows users to intercept drawing if they want
			///// </summary>
			///// <param name="e"></param>
			///// <returns></returns>
			//protected virtual bool OnBeforeDrawing(MapDrawArgs e)
			//{
			//    if (BeforeDrawing == null) return false;
			//    GeoDrawVerifyArgs args = new GeoDrawVerifyArgs(e);
			//    BeforeDrawing(this, args);
			//    return args.Handled;
			//}
			/// <summary>
			/// This allows sub-classes to customize the drawing that occurs.  All drawing is done
			/// in the image coordinate space, where 0,0 is the upper left corner of the image.
			/// </summary>
			/// <param name="e">A PaintEventArgs where the graphics object is already in image coordinates</param>
		protected:
			virtual void OnDraw(MapDrawArgs ^e);

			/// <summary>
			/// Forces this tool to execute whatever behavior should occur during a double click even on the panel
			/// </summary>
			/// <param name="e"></param>
		public:
			virtual void DoMouseDoubleClick(GeoMouseArgs ^e) sealed;
			/// <summary>
			/// Fires the DoubleClick event
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseDoubleClick(GeoMouseArgs ^e);

			/// <summary>
			/// Instructs this tool to 
			/// </summary>
			/// <param name="e"></param>
		public:
			void DoKeyUp(KeyEventArgs ^e);
			/// <summary>
			/// fires the KeyUp event
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnKeyUp(KeyEventArgs ^e);

			/// <summary>
			/// Instructs this tool to perform any actions that should occur on the MouseDown event
			/// </summary>
			/// <param name="e">A MouseEventArgs relative to the drawing panel</param>
		public:
			virtual void DoMouseDown(GeoMouseArgs ^e) sealed;
			/// <summary>
			/// fires the MouseDown event
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseDown(GeoMouseArgs ^e);

			/// <summary>
			/// Instructs this tool to perform any actions that should occur on the MouseUp event
			/// </summary>
			/// <param name="e">A MouseEventArgs relative to the drawing panel</param>
		public:
			virtual void DoMouseUp(GeoMouseArgs ^e) sealed;
			/// <summary>
			/// Fires the MouseUP event
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseUp(GeoMouseArgs ^e);

			/// <summary>
			/// Instructs this tool to perform any actions that should occur on the MouseMove event
			/// </summary>
			/// <param name="e">A MouseEventArgs relative to the drawing panel</param>
		public:
			virtual void DoMouseMove(GeoMouseArgs ^e) sealed;
			/// <summary>
			/// allows for inheriting tools to control OnMouseMove
			/// </summary>
			/// <param name="e">A GeoMouseArgs parameter</param>
		protected:
			virtual void OnMouseMove(GeoMouseArgs ^e);

			/// <summary>
			/// Instructs this tool to perform any actions that should occur on the MouseWheel event
			/// </summary>
			/// <param name="e">A MouseEventArgs relative to the drawing panel</param>
		public:
			virtual void DoMouseWheel(GeoMouseArgs ^e) sealed;
			/// <summary>
			/// Allows for inheriting tools to override the behavior
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseWheel(GeoMouseArgs ^e);




			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Describes a button image
			/// </summary>
		public:
			[Category("Appearance"), Description("This controls is the image that will be used for buttons that activate this tool.")]
			property Image ^ButtonImage
			{
				virtual Image ^get() sealed;
				virtual void set(Image ^value) sealed;
			}

			/// <summary>
			/// This controls the cursor that this tool uses, unless the action has been cancelled by attempting
			/// to use the tool outside the bounds of the image.
			/// </summary>
			[Category("Appearance"), Description("This controls the cursor that this tool uses, unless the action has been cancelled by attempting to use the tool outside the bounds of the image.")]
			property Bitmap ^CursorBitmap
			{
				virtual Bitmap ^get() sealed;
				virtual void set(Bitmap ^value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean that is true if this tool should be handed drawing instructions
			/// from the screen.
			/// </summary>
			property bool Enabled
			{
				virtual bool get() sealed;
			protected:
				virtual void set(bool value) sealed; // Externally you can only Activate or Deactivate, not directly enable/disable

			}

			/// <summary>
			/// Gets or sets the basic map that this tool interacts with.  This can alternately be set using 
			/// the Init method.
			/// </summary>
			property Map ^Map
			{
				virtual Map ^get() sealed;
				virtual void set(Map ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the name that attempts to identify this plugin uniquely.  If the 
			/// name is already in the tools list, this will modify the name stored here.
			/// </summary>
			property String ^Name
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// If this is false, then the typical contents from the map's back buffer are drawn first,
			/// followed by the contents of this tool.
			/// </summary>
			property bool PreventBackBuffer
			{
				virtual bool get();
			protected:
				virtual void set(bool value);
			}



			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Forces activation
			/// </summary>
			virtual void Activate() sealed;

			/// <summary>
			/// Deactivate is like when someone clicks on a different button.  It may not
			/// involve the whole plugin being unloaded.
			/// </summary>
			virtual void Deactivate() sealed;

			/// <summary>
			/// Here, the entire plugin is unloading, so if there are any residual states
			/// that are not taken care of, this should remove them.
			/// </summary>
			virtual void Unload() sealed;

			/// <summary>
			/// This occurs when the entire plugin is being unloaded.
			/// </summary>
		protected:
			virtual void OnUnload();

			/// <summary>
			/// This is fired when enabled is set to true, and firing this will set enabled to true
			/// </summary>
			virtual void OnActivate();

			/// <summary>
			/// this is fired when enabled is set to false, and firing this will set enabled to false.
			/// </summary>
			virtual void OnDeactivate();

			///// <summary>
			///// Clean up any resources being used.
			///// </summary>
			///// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			//protected override void Dispose(bool disposing)
			//{
			//    if (disposing && (components != null))
			//    {
			//        components.Dispose();
			//    }
			//    base.Dispose(disposing);
			//}



			#pragma endregion

		};
	}
}
