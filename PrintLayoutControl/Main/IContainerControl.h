#pragma once

#include "IScrollableControl.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;

namespace TopoGraphicxGIS
{
	namespace Main
	{
		/// <summary>
		/// The easiest way to implement this interface is to inherit System.ContainerControl
		/// </summary>
		public interface class IContainerControlOld : IScrollableControl
		{
			#pragma region Methods

			/// <summary>
			/// Performs scaling of the container control and its children.
			/// </summary>
			void PerformAutoScale();

			/// <summary>
			/// Verifies the value of the control that is losing focus; conditionally dependent on whether automatic validation is turned on.
			/// </summary>
			/// <param name="checkAutoValidate">If true, the value of the</param>
			/// <returns>true if validation is successful; otherwise, false.</returns>
			bool Validate(bool checkAutoValidate);

			/// <summary>
			/// Verifies the value of the control losing focus by causing the System.Windows.Forms.Control.Validating and System.Windows.Forms.Control.Validated events to occur, in that order.
			/// </summary>
			/// <returns>true if validation is successful; otherwise, false.</returns>
			bool Validate();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the active control on the container control.
			/// </summary>
			/// <returns>
			/// The System.Windows.Forms.Control that is currently active on the System.Windows.Forms.ContainerControl.
			/// </returns>
			property System::Windows::Forms::Control ^ActiveControl{System::Windows::Forms::Control ^get(); void set(System::Windows::Forms::Control ^value);}


			/// <summary>
			/// Gets or sets the dimensions that the control was designed to.
			/// </summary>
			/// <returns>
			/// A System.Drawing.SizeF containing the dots per inch (DPI) or System.Drawing.Font size that the control was designed to.
			/// </returns>
			/// <exception cref="System.ArgumentOutOfRangeException">The width or height of the System.Drawing.SizeF value is less than 0 when setting this value.</exception>
			property System::Drawing::SizeF ^AutoScaleDimensions{System::Drawing::SizeF ^get(); void set(System::Drawing::SizeF ^value);}

			/// <summary>
			/// Gets or sets the automatic scaling mode of the control.
			/// </summary>
			/// <returns>
			/// An System.Windows.Forms.AutoScaleMode that represents the current scaling mode. The default is System.Windows.Forms.AutoScaleMode.None.
			/// </returns>
			/// <exception cref="System.ComponentModel.InvalidEnumArgumentException">An System.Windows.Forms.AutoScaleMode value that is not valid was used to set this property.</exception>
			property System::Windows::Forms::AutoScaleMode ^AutoScaleMode{System::Windows::Forms::AutoScaleMode ^get(); void set(System::Windows::Forms::AutoScaleMode ^value);}

			/// <summary>
			/// Gets the current run-time dimensions of the screen.
			/// </summary>
			/// <returns>
			/// A System.Drawing.SizeF containing the current dots per inch (DPI) or System.Drawing.Font size of the screen.
			/// </returns>
			/// <exception cref="System.ComponentModel.Win32Exception">A Win32 device context could not be created for the current screen.</exception>
			property System::Drawing::SizeF ^CurrentAutoScaleDimensions{System::Drawing::SizeF ^get();}

			/// <summary>
			/// Gets the form that the container control is assigned to.
			/// </summary>
			/// <returns>
			/// The System.Windows.Forms.Form that the container control is assigned to.
			/// </returns>
			property System::Windows::Forms::Form ^ParentForm{System::Windows::Forms::Form ^get();}

			#pragma endregion

		};
	}
}
