#pragma once

#include "ValidTextBox.h"

//********************************************************************************************************
// Product Name: SketchPad.Components.exe 
// Description:  An open source drawing pad that is super simple, but extendable
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from SketchPad.Components.exe
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/8/2008 1:01:26 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Text;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// This parses the input values and changes the background color to salmon
		/// if the value won't work as a degree.
		/// </summary>
		private ref class AngleTextBox : ValidTextBox
		{
			#pragma region Events

			/// <summary>
			/// Occurs continuously as someone drags the angle control around
			/// </summary>
		public:
			event EventHandler ^AngleChanged;

			#pragma endregion

			#pragma region Private Variables


		private:
			int _angle = 0;
			int _minAngle = 0;
			int _maxAngle = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of AngleTextBox
			/// </summary>
		public:
			AngleTextBox();



			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the integer angle for this textbox.
			/// </summary>
			property int Angle
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the minimum valid angle.  An angle below the minimum will
			/// register an error and show the error color.
			/// </summary>
			property int MinAngle
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the maximum valid angle.  An angle above the maximum will
			/// register an error and show the error color.
			/// </summary>
			property int MaxAngle
			{
				int get();
				void set(int value);
			}

			#pragma endregion

			/// <summary>
			/// Fires the TextChanged method and also determines whether or not the text is a valid integer.
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnTextChanged(EventArgs ^e) override;

			/// <summary>
			/// Fires the AngleChanged event
			/// </summary>
			/// <param name="e"></param>
			void OnAngleChanged(EventArgs ^e);


		};
	}
}
