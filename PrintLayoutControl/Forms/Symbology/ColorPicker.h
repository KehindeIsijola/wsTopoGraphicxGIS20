#pragma once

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
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created February 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
// 9/21/09: Chris Wilson - aligned controls, removed min/max buttons, added help button, border
//          now fixeddialog, showontaskbar set to false
//********************************************************************************************************
using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// A form for selecting colors
		/// </summary>
		public ref class ColorPicker : System::Windows::Forms::Form
		{
			#pragma region Events

			/// <summary>
			/// Occurs when the Apply button is pressed, implying to set the changes using the current colorbreak.
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			#pragma endregion

			#pragma region Private Variables



			// Designer variables
		private:
			GroupBox ^grpPreview;
			Label ^lblPreview;
			Components::mwStatusStrip ^mwStatusStrip1;
			ToolStripStatusLabel ^statusText;
			ToolStripProgressBar ^statusProgress;
			Components::GradientControl ^grdSlider;
			TopoGraphicxGIS::Components::DialogButtons ^dialogButtons1;
			TableLayoutPanel ^tableLayoutPanel1;
			HelpProvider ^helpProvider1;

			initonly IColorCategory ^_rasterCategory;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of this form.
			/// </summary>
		public:
			virtual ~ColorPicker()
			{
				this->DisposeObject(true);
			}

		private protected:
			!ColorPicker()
			{
				this->DisposeObject(false);
			}

		public:
			ColorPicker();

		private:
			void GrdSliderGradientChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Constructs a new instance and sets it up for a specific color break
			/// </summary>
			/// <param name="rasterCategory"></param>
		public:
			ColorPicker(IColorCategory ^rasterCategory);
			/// <summary>
			/// Constructs a new instance and sets up the colors, but won;t allow
			/// </summary>
			/// <param name="startColor"></param>
			/// <param name="endColor"></param>
			ColorPicker(Color startColor, Color endColor);



			#pragma endregion







			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer ^components = nullptr;

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			#pragma endregion











			#pragma region Properties

			/// <summary>
			/// Gets or sets the start color for this dialog
			/// </summary>
		public:
			[Category("Appearance"), Description("Gets or sets the start color for this dialog")]
			property Color LowColor
			{
				Color get();
				void set(Color value);
			}

			/// <summary>
			/// Gets or sets the end color for this dialog
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the end color for this dialog")]
			property Color HighColor
			{
				Color get();
				void set(Color value);
			}

			/// <summary>
			/// Gets the IProgressHandler version of the status bar on this form
			/// </summary>
			property IProgressHandler ^ProgressHandler
			{
				IProgressHandler ^get();

			}

			#pragma endregion

			#pragma region Event Handlers

		private:
			void BtnCancelClick(Object ^sender, EventArgs ^e);

			void BtnOkClick(Object ^sender, EventArgs ^e);

			void LblPreviewPaint(Object ^sender, PaintEventArgs ^e);

			#pragma endregion


			#pragma region Private Methods

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			void UpdatePreview(PaintEventArgs ^e);


			#pragma endregion

			void btnApply_Click(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
		protected:
			virtual void OnChangesApplied();




		};
	}
}
