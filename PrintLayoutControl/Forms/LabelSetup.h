#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core assembly for the TopoGraphicxGIS 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/20/2008 9:11:11 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// frmLabelSetup
		/// </summary>
		public ref class LabelSetup : System::Windows::Forms::Form
		{

			#pragma region Events

			/// <summary>
			/// Occurs after the Apply button has been pressed
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			#pragma endregion

			#pragma region Private Variables

			//private string _expression;
		private:
			Button ^cmdOK;
			Button ^cmdCancel;
			Button ^cmdApply;

			//private ITextSymbolizer _symbolizer;
			TabControl ^tabs;
			TabPage ^tabExpression;
			TabPage ^tabBasic;
			TabPage ^tabAdvanced;
			Panel ^panel1;
			TabPage ^tabMembers;
			SplitContainer ^splitContainer1;
			ListBox ^lbCategories;
			Panel ^panel2;
			Label ^lblSymbolGroups;
			Label ^lblHelp;
			ToolTip ^ttLabelSetup;
			ColorBox ^clrHalo;
			CheckBox ^chkHalo;
			ComboBox ^cmbAlignment;
			CheckBox ^chkShadow;
			CheckBox ^chkBorder;
			SQLQueryControl ^sqlExpression;
			SQLQueryControl ^sqlMembers;
			Label ^lblFamily;
			FontFamilyControl ^ffcFamilyName;
			ComboBox ^cmbStyle;
			ComboBox ^cmbSize;
			Label ^label2;
			Label ^label1;
			Label ^lblPreview;


			ILabelLayer ^_layer;
			ILabelCategory ^_activeCategory;
			Button ^btnAdd;
			Panel ^panel3;
			Button ^btnSubtract;
			Button ^btnCategoryDown;
			Button ^btnCategoryUp;
			GroupBox ^gpbFont;
			GroupBox ^gpbBorderColor;
			GroupBox ^gpbBackgroundColor;
			CheckBox ^chkBackgroundColor;
			GroupBox ^groupBox1;
			GroupBox ^gpbUseLabelShadow;
			Label ^label4;
			Label ^label3;
			ComboBox ^cmbLabelingMethod;
			ComboBox ^cmbLabelParts;
			Label ^label5;
			ColorButton ^colorButtonShadow;
			Label ^label6;
			RampSlider ^sliderOpacityShadow;
			NumericUpDown ^UpDownShadowOffsetX;
			NumericUpDown ^UpDownShadowOffsetY;
			Label ^label9;
			Label ^label8;
			Label ^label7;
			// private LabelAlignmentControl labelAlignmentControl1;
			Label ^label10;
			GroupBox ^grpOffset;
			NumericUpDown ^nudYOffset;
			Label ^label11;
			Label ^label12;
			NumericUpDown ^nudXOffset;
			LabelAlignmentControl ^labelAlignmentControl1;
			RampSlider ^sldBackgroundOpacity;
			ColorButton ^cbBackgroundColor;
			RampSlider ^sldBorderOpacity;
			ColorButton ^cbBorderColor;
			RampSlider ^sldFontOpacity;
			ColorButton ^cbFontColor;
			CheckBox ^chkPrioritizeLow;
			CheckBox ^chkPreventCollision;
			Label ^lblPriorityField;
			ComboBox ^cmbPriorityField;
			Label ^lblFontColor;

			/// <summary>
			/// Required designer variable.
			/// </summary>
			IContainer ^components;

			bool _ignoreUpdates = false;



			#pragma endregion


			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~LabelSetup()
			{
				this->DisposeObject(true);
			}

		private protected:
			!LabelSetup()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			void chkShadow_CheckedChanged(Object ^sender, EventArgs ^e);

			void chkHalo_CheckedChanged(Object ^sender, EventArgs ^e);

			void clrHalo_SelectedItemChanged(Object ^sender, EventArgs ^e);

			void chkBorder_CheckedChanged(Object ^sender, EventArgs ^e);

			void cmbAlignment_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void sqlMembers_ExpressionTextChanged(Object ^sender, EventArgs ^e);

			void sqlExpression_ExpressionTextChanged(Object ^sender, EventArgs ^e);






			void fontFamilyControl1_SelectedItemChanged(Object ^sender, EventArgs ^e);

			void UpdateFontStyles();



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of frmLabelSetup
			/// </summary>
		public:
			LabelSetup();

		private:
			void TabsSelecting(Object ^sender, TabControlCancelEventArgs ^e);



			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the layer to use for defining this dialog
			/// </summary>
		public:
			property ILabelLayer ^Layer
			{
				ILabelLayer ^get();
				void set(ILabelLayer ^value);
			}

			#pragma endregion



			#pragma region Event Handlers

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Occurs when the form is closing to prevent it from being disposed.
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnClosing(CancelEventArgs ^e) override;

			/// <summary>
			/// Fires the ChangesApplied event.
			/// </summary>
			virtual void OnChangesApplied();


			#pragma endregion

			#pragma region Private Functions

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			#pragma endregion

			void cmdCancel_Click(Object ^sender, EventArgs ^e);

			void cmdOK_Click(Object ^sender, EventArgs ^e);

			void cmdApply_Click(Object ^sender, EventArgs ^e);

			void cmbStyle_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Updates any content that visually displays the currently selected characteristics.
			/// </summary>
		public:
			void UpdatePreview();

		private:
			void cmbSize_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// When the layer is updated or configured, this updates the data table aspects if possible.
			/// </summary>
		public:
			void UpdateLayer();

		private:
			void lbCategories_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void UpdateControls();


			void btnCategoryUp_Click(Object ^sender, EventArgs ^e);

			void btnCategoryDown_Click(Object ^sender, EventArgs ^e);

			void btnAdd_Click(Object ^sender, EventArgs ^e);

			void btnSubtract_Click(Object ^sender, EventArgs ^e);

			void UpdateCategories();

			void chkBackgroundColor_CheckedChanged(Object ^sender, EventArgs ^e);

			void cmbLabelingMethod_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void cmbLabelParts_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void colorButtonShadow_ColorChanged(Object ^sender, EventArgs ^e);

			void sliderOpacityShadow_ValueChanged(Object ^sender, EventArgs ^e);

			void UpDownShadowOffsetY_ValueChanged(Object ^sender, EventArgs ^e);

			void UpDownShadowOffsetX_ValueChanged(Object ^sender, EventArgs ^e);



			void nudYOffset_ValueChanged(Object ^sender, EventArgs ^e);

			void nudXOffset_ValueChanged(Object ^sender, EventArgs ^e);

			void labelAlignmentControl1_ValueChanged(Object ^sender, EventArgs ^e);



			void rampSlider1_ValueChanged(Object ^sender, EventArgs ^e);

			void gpbBackgroundColor_Enter(Object ^sender, EventArgs ^e);

			void cbBackgroundColor_ColorChanged(Object ^sender, EventArgs ^e);

			void cbBorderColor_ColorChanged(Object ^sender, EventArgs ^e);

			void cbFontColor_ColorChanged(Object ^sender, EventArgs ^e);

			void cmbPriorityField_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void chkPrioritizeLow_CheckedChanged(Object ^sender, EventArgs ^e);

			void chkPreventCollision_CheckedChanged(Object ^sender, EventArgs ^e);


		};
	}
}
