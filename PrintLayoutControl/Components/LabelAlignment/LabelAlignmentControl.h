#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class LabelAlignmentPicker; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/22/2009 11:21:01 AM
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
	namespace Components
	{


		/// <summary>
		/// LabelAlignmentControl
		/// </summary>
		[DefaultEvent("ValueChanged"), DefaultProperty("Value")]
		public ref class LabelAlignmentControl : UserControl
		{
			/// <summary>
			/// Occurs after the drop-down has been used to select a value.
			/// </summary>
		public:
			event EventHandler ^ValueChanged;
		private:
			Button ^btnDrop;
			LabelAlignmentPicker ^labelAlignmentPicker1;
			Label ^lblAlignmentText;
			#pragma region Private Variables

			/// <summary> 
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LabelAlignmentControl
			/// </summary>
		public:
			LabelAlignmentControl();

		private:
			void labelAlignmentPicker1_ValueChanged(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Occurs when the value is changed and fires the ValueChanged event
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
		protected:
			virtual void OnValueChanged(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the actual value currently being represented in the control.
			/// </summary>
		public:
			[Category("Data"), Description("Gets or sets the actual value currently being represented in the control.")]
			property ContentAlignment ^Value
			{
				ContentAlignment ^get();
				void set(ContentAlignment ^value);

			}


			#pragma endregion

			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();
			#pragma endregion

			void btnDrop_Click(Object ^sender, EventArgs ^e);

		};
	}
}
