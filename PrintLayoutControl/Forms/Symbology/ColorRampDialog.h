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
// The Initial Developer of this Original Code is Ted Dunsford. Created February 28, 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
// 9/21/09: Chris Wilson - reformatted form for consistency
//********************************************************************************************************
using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// A form for selecting colors
		/// </summary>
		public ref class RampColorDialog : System::Windows::Forms::Form
		{

			#pragma region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer ^components = nullptr;

			// Designer variables
			System::Windows::Forms::GroupBox ^grpLowColor;
			System::Windows::Forms::GroupBox ^grpHighColor;
			System::Windows::Forms::Label ^lblOrFrom1;
			System::Windows::Forms::LinkLabel ^llLowColor;
			System::Windows::Forms::Label ^lblLowColor;
			System::Windows::Forms::LinkLabel ^llHighColor;
			System::Windows::Forms::Label ^lblHighColor;
			System::Windows::Forms::Label ^label1;
			System::Windows::Forms::GroupBox ^grpPreview;
			System::Windows::Forms::Label ^lblPreview;
			Label ^lblNumBreaks;
			TextBox ^txtNumBreaks;
			CheckBox ^chkContinuous;
			ToolTip ^tipColorRamp;
			TabControl ^tabRampStyle;
			TabPage ^tabTwoColorPage;
			TabPage ^tabHSB;
			RadioButton ^radBrightness;
			RadioButton ^radSaturation;
			RadioButton ^radHue;
			GroupBox ^grpBaseColor;
			Label ^label2;
			LinkLabel ^llBaseColor;
			Label ^lblBaseColor;
			RadioButton ^radDescending;
			RadioButton ^radAscending;
			GroupBox ^grbOrder;
			TopoGraphicxGIS::Components::ColorDropDown ^cddLowColor;
			TopoGraphicxGIS::Components::ColorDropDown ^cddHighColor;
			TopoGraphicxGIS::Components::ColorDropDown ^cddBaseColor;
			Label ^lblMaximum;
			Label ^lblMinimum;
			DialogButtons ^dialogButtons1;
			TableLayoutPanel ^tableLayoutPanel1;
			Panel ^panel1;

			IColorRampBuilder ^_colorRampBuilder;



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of this form.
			/// </summary>
		public:
			virtual ~RampColorDialog()
			{
				this->DisposeObject(true);
			}

		private protected:
			!RampColorDialog()
			{
				this->DisposeObject(false);
			}

		public:
			RampColorDialog();





			/// <summary>
			/// Constructs a new instance and sets it up for a specific color break
			/// </summary>
			/// <param name="colorRampBuilder"></param>
			RampColorDialog(IColorRampBuilder ^colorRampBuilder);


			#pragma endregion

			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();



			#pragma endregion



			#pragma region Properties

			/// <summary>
			/// Gets or sets the end color for this dialog
			/// </summary>
		public:
			[Category("Appearance"), Description("Gets or sets the end color for this dialog")]
			property Color HighColor
			{
				Color get();
				void set(Color value);
			}

			/// <summary>
			/// Gets or sets the start color for this dialog
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the start color for this dialog")]
			property Color LowColor
			{
				Color get();
				void set(Color value);
			}


			/// <summary>
			/// Gets or sets the RasterSymbolizer that is being described by this dialog.
			/// </summary>
			[Category("Data"), Description("Gets or sets the raster symbolizer for this dialog.")]
			property IColorRampBuilder ^ColorRampBuilder
			{
				IColorRampBuilder ^get();
				void set(IColorRampBuilder ^value);
			}

			/// <summary>
			/// Gets a boolean that is true if the Hue, Saturation, Brightness mode is engaged.
			/// </summary>
			property bool IsHueSatBright
			{
				bool get();

			}

			#pragma endregion

			#pragma region Event Handlers

		private:
			void btnCancel_Click(Object ^sender, EventArgs ^e);

			void btnOk_Click(Object ^sender, EventArgs ^e);


			void cddHighColor_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void cddLowColor_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void CddBaseColorSelectedIndexChanged(Object ^sender, EventArgs ^e);


			void lblBaseColor_Click(Object ^sender, EventArgs ^e);

			void lblHighColor_Click(Object ^sender, EventArgs ^e);

			void lblPreview_Paint(Object ^sender, PaintEventArgs ^e);

			void lblLowColor_Click(Object ^sender, EventArgs ^e);

			void llBaseColor_Click(Object ^sender, EventArgs ^e);


			void llLowColor_LinkClicked(Object ^sender, LinkLabelLinkClickedEventArgs ^e);

			void llHighColor_LinkClicked(Object ^sender, LinkLabelLinkClickedEventArgs ^e);


			#pragma endregion


			#pragma region Private Methods

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			/// <summary>
			/// Updates the preview based on whatever the colorbreaks have... but the apply button is used to
			/// change the values in the color breaks.
			/// </summary>
			void UpdatePreview();



			#pragma endregion


			void btnApply_Click(Object ^sender, EventArgs ^e);






		};
	}
}
