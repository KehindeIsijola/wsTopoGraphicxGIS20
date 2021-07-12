#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include <string>
#include <vector>
#include <any>
#include "tangible_event.h"

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core assembly for the MapWindow 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/20/2008 9:11:11 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace MapWindow::Components;
using namespace MapWindow::Drawing;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// frmLabelSetup
		/// </summary>
		class LabelSetup : public System::Windows::Forms::Form
		{

	//		#region Events

			/// <summary>
			/// Occurs after the Apply button has been pressed
			/// </summary>
		public:
			TangibleEvent<EventHandler> *ChangesApplied = new TangibleEvent<EventHandler>();

	//		#endregion

	//		#region Private Variables

			//private string _expression;
		private:
			Button *cmdOK;
			Button *cmdCancel;
			Button *cmdApply;

			//private ITextSymbolizer _symbolizer;
			TabControl *tabs;
			TabPage *tabExpression;
			TabPage *tabBasic;
			TabPage *tabAdvanced;
			Panel *panel1;
			TabPage *tabMembers;
			SplitContainer *splitContainer1;
			ListBox *lbCategories;
			Panel *panel2;
			Label *lblSymbolGroups;
			Label *lblHelp;
			ToolTip *ttLabelSetup;
			ColorBox *clrHalo;
			CheckBox *chkHalo;
			ComboBox *cmbAlignment;
			CheckBox *chkShadow;
			CheckBox *chkBorder;
			SQLQueryControl *sqlExpression;
			SQLQueryControl *sqlMembers;
			Label *lblFamily;
			FontFamilyControl *ffcFamilyName;
			ComboBox *cmbStyle;
			ComboBox *cmbSize;
			Label *label2;
			Label *label1;
			Label *lblPreview;


			ILabelLayer *_layer;
			ILabelCategory *_activeCategory;
			Button *btnAdd;
			Panel *panel3;
			Button *btnSubtract;
			Button *btnCategoryDown;
			Button *btnCategoryUp;
			GroupBox *gpbFont;
			GroupBox *gpbBorderColor;
			GroupBox *gpbBackgroundColor;
			CheckBox *chkBackgroundColor;
			GroupBox *groupBox1;
			GroupBox *gpbUseLabelShadow;
			Label *label4;
			Label *label3;
			ComboBox *cmbLabelingMethod;
			ComboBox *cmbLabelParts;
			Label *label5;
			ColorButton *colorButtonShadow;
			Label *label6;
			RampSlider *sliderOpacityShadow;
			NumericUpDown *UpDownShadowOffsetX;
			NumericUpDown *UpDownShadowOffsetY;
			Label *label9;
			Label *label8;
			Label *label7;
			// private LabelAlignmentControl labelAlignmentControl1;
			Label *label10;
			GroupBox *grpOffset;
			NumericUpDown *nudYOffset;
			Label *label11;
			Label *label12;
			NumericUpDown *nudXOffset;
			LabelAlignmentControl *labelAlignmentControl1;
			RampSlider *sldBackgroundOpacity;
			ColorButton *cbBackgroundColor;
			RampSlider *sldBorderOpacity;
			ColorButton *cbBorderColor;
			RampSlider *sldFontOpacity;
			ColorButton *cbFontColor;
			CheckBox *chkPrioritizeLow;
			CheckBox *chkPreventCollision;
			Label *lblPriorityField;
			ComboBox *cmbPriorityField;
			Label *lblFontColor;

			/// <summary>
			/// Required designer variable.
			/// </summary>
			IContainer *components;

			bool _ignoreUpdates = false;



	//		#endregion


	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~LabelSetup()
			{
				this->Dispose(true);

				delete cmdOK;
				delete cmdCancel;
				delete cmdApply;
				delete tabs;
				delete tabExpression;
				delete tabBasic;
				delete tabAdvanced;
				delete panel1;
				delete tabMembers;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
