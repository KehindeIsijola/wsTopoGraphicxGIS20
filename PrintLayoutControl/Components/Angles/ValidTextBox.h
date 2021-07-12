#pragma once

#include "IErrorCheck.h"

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
		private ref class ValidTextBox : TextBox, IErrorCheck
		{

			#pragma region Private Variables

		private:
			Color ^_errorBackgroundColor;
			Color ^_normalBackgroundColor;
			ToolTip ^_toolTip;
			bool _hasError = false;
			String ^_errorMessage;
			String ^_name;
			String ^_normalToolTipText;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of AngleTextBox
			/// </summary>
		public:
			ValidTextBox();



			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the text that should appear as the mouse hovers over this textbox
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the text that this control should display when not showing an error.")]
			property String ^NormalToolTipText
			{
				String ^get();
				void set(String ^value);
			}


			/// <summary>
			/// Gets a boolean indicating if this textbox has an error.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool HasError
			{
				virtual bool get() sealed;
			protected:
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets a string indicating the current error for this control.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^ErrorMessage
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// This changes the error text, 
			/// </summary>
			void ClearError();

			/// <summary>
			/// Gets or sets the formatted name to use for this control in an error message.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the formatted name to use for this control in an error message.")]
			property String ^MessageName
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}



			/// <summary>
			/// Hide the actual BackColor property which will be controlled
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Color ^BackColor
			{
				virtual Color ^get() override;
				virtual void set(Color ^value) override;
			}

			/// <summary>
			/// Gets or sets the background color of this control if the text is not valid.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the background color of this control if the text is not valid.")]
			property Color ^ErrorBackgroundColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the normal background color for when the value is valid.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the normal background color for when the value is valid.")]
			property Color ^NormalBackgroundColor
			{
				Color ^get();
				void set(Color ^value);
			}

			#pragma endregion






		};
	}
}
