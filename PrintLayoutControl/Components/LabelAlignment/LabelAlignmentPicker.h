#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class LabelAlignmentButton; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/22/2009 8:34:44 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// LabelAlignmentControl
		/// </summary>
		[DefaultEvent("ValueChanged"), DefaultProperty("Value")]
		public ref class LabelAlignmentPicker : Control
		{
			#pragma region Events

			/// <summary>
			/// Occurs when the value has changed
			/// </summary>
		public:
			event EventHandler ^ValueChanged;

			#pragma endregion

			#pragma region Private Variables

		private:
			ContentAlignment ^_value;
			initonly Dictionary<ContentAlignment^, LabelAlignmentButton^> ^_buttons;
			ContentAlignment ^_highlight;
			initonly Timer ^_exitTimer;
			bool _timerIsActive = false;
			int _padding = 0;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LabelAlignmentControl
			/// </summary>
		public:
			LabelAlignmentPicker();

		private:
			void ExitTimerTick(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Prevent flicker
			/// </summary>
			/// <param name="pevent"></param>
		protected:
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

			/// <summary>
			/// Custom drawing
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaint(PaintEventArgs ^e) override;

			/// <summary>
			/// Handles the actual drawing for this control.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			virtual void OnDraw(Graphics ^g, Rectangle ^clipRectangle);

			/// <summary>
			/// A mouse up event will alter the button that is currently selected
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(MouseEventArgs ^e) override;

			/// <summary>
			/// Fires the Value Changed event
			/// </summary>
			/// <param name="sender"></param>
			virtual void OnValueChanged(LabelAlignmentButton ^sender);

			/// <summary>
			/// Handles mouse movements that highlight internal buttons
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseMove(MouseEventArgs ^e) override;

			/// <summary>
			/// Occurs when this is resized
			/// </summary>
			/// <param name="e"></param>
			virtual void OnResize(EventArgs ^e) override;

		private:
			void ResizeButtons();


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the content alignment for this control
			/// </summary>
		public:
			property ContentAlignment ^Value
			{
				ContentAlignment ^get();
				void set(ContentAlignment ^value);
			}

			/// <summary>
			/// Gets an integer value representing how much to separate the
			/// interior region of the buttons.
			/// </summary>
			property int Padding
			{
				int get() new;
				void set(int value) new;
			}

			#pragma endregion



		};
	}
}
