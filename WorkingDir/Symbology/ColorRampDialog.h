#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <vector>
#include <any>
#include "floating_point_to_integer.h"

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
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
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created February 28, 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
// 9/21/09: Chris Wilson - reformatted form for consistency
//********************************************************************************************************
using namespace MapWindow::Main;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// A form for selecting colors
		/// </summary>
		class RampColorDialog : public System::Windows::Forms::Form
		{

	//		#region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer *components = nullptr;

			// Designer variables
			System::Windows::Forms::GroupBox *grpLowColor;
			System::Windows::Forms::GroupBox *grpHighColor;
			System::Windows::Forms::Label *lblOrFrom1;
			System::Windows::Forms::LinkLabel *llLowColor;
			System::Windows::Forms::Label *lblLowColor;
			System::Windows::Forms::LinkLabel *llHighColor;
			System::Windows::Forms::Label *lblHighColor;
			System::Windows::Forms::Label *label1;
			System::Windows::Forms::GroupBox *grpPreview;
			System::Windows::Forms::Label *lblPreview;
			Label *lblNumBreaks;
			TextBox *txtNumBreaks;
			CheckBox *chkContinuous;
			ToolTip *tipColorRamp;
			TabControl *tabRampStyle;
			TabPage *tabTwoColorPage;
			TabPage *tabHSB;
			RadioButton *radBrightness;
			RadioButton *radSaturation;
			RadioButton *radHue;
			GroupBox *grpBaseColor;
			Label *label2;
			LinkLabel *llBaseColor;
			Label *lblBaseColor;
			RadioButton *radDescending;
			RadioButton *radAscending;
			GroupBox *grbOrder;
			MapWindow::Components::ColorDropDown *cddLowColor;
			MapWindow::Components::ColorDropDown *cddHighColor;
			MapWindow::Components::ColorDropDown *cddBaseColor;
			Label *lblMaximum;
			Label *lblMinimum;
			DialogButtons *dialogButtons1;
			TableLayoutPanel *tableLayoutPanel1;
			Panel *panel1;

			IColorRampBuilder *_colorRampBuilder;



	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of this form.
			/// </summary>
		public:
			virtual ~RampColorDialog()
			{
				this->Dispose(true);

				delete components;
				delete grpLowColor;
				delete grpHighColor;
				delete lblOrFrom1;
				delete llLowColor;
				delete lblLowColor;
				delete llHighColor;
				delete lblHighColor;
				delete label1;
				delete grpPreview;
				delete lblPreview;
				delete lblNumBreaks;
				delete txtNumBreaks;
				delete chkContinuous;
				delete tipColorRamp;
				delete tabRampStyle;
				delete tabTwoColorPage;
				delete tabHSB;
				delete radBrightness;
				delete radSaturation;
				delete radHue;
				delete grpBaseColor;
				delete label2;
				delete llBaseColor;
				delete lblBaseColor;
				delete radDescending;
				delete radAscending;
				delete grbOrder;
				delete cddLowColor;
				delete cddHighColor;
				delete cddBaseColor;
				delete lblMaximum;
				delete lblMinimum;
				delete dialogButtons1;
				delete tableLayoutPanel1;
				delete panel1;
				delete _colorRampBuilder;
			}

			RampColorDialog();





			/// <summary>
			/// Constructs a new instance and sets it up for a specific color break
			/// </summary>
			/// <param name="colorRampBuilder"></param>
			RampColorDialog(IColorRampBuilder *colorRampBuilder);


	//		#endregion

	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();



	//		#endregion



	//		#region Properties

			/// <summary>
			/// Gets or sets the end color for this dialog
			/// </summary>
		public:
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Category("Appearance"), Description("Gets or sets the end color for this dialog")] public Color HighColor
			Color *getHighColor() const;
			void setHighColor(Color *value);

			/// <summary>
			/// Gets or sets the start color for this dialog
			/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Category("Appearance"),Description("Gets or sets the start color for this dialog")] public Color LowColor
			Color *getLowColor() const;
			void setLowColor(Color *value);


			/// <summary>
			/// Gets or sets the RasterSymbolizer that is being described by this dialog.
			/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [Category("Data"), Description("Gets or sets the raster symbolizer for this dialog.")] public IColorRampBuilder ColorRampBuilder

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
