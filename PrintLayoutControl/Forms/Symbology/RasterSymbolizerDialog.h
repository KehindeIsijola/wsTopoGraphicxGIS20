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
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/24/2008 6:55:40 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// A ColorBreakEditor form for rasters
		/// </summary>
		public ref class RasterSymbolizerDialog : System::Windows::Forms::Form
		{
			#pragma region Private Variables

		private:
			IRasterSymbolizer ^_rasterSymbolizer;
			IRasterSymbolizer ^_backupCopy;

			/// <summary>
			/// Required designer variable.
			/// </summary>
			IContainer ^components;

			// Designer Variables
			Button ^btnOK;
			Button ^btnApply;
			Panel ^pnlHeader;
			Panel ^pnlFooter;
			Button ^btnCancel;
			Panel ^pnlColorBreakEditor;
			ColorBreakViewer ^csvEditor;
			ToolStrip ^tsbMinus;
			ToolStripButton ^tsbOpen;
			ToolStripButton ^tsbSave;
			ToolStripButton ^tsbAdd;
			ToolStripButton ^tsbRemove;
			CheckBox ^chkComputeHillshade;
			ToolStripSplitButton ^tsbWizard;
			ToolStripMenuItem ^mnuColorRamp;
			ToolStripMenuItem ^mnuEqualBreaks;
			ToolStripMenuItem ^mnuUniqueValues;
			ToolStripMenuItem ^mnuPredefined;
			ComboBox ^cmbGradientStyle;
			Label ^lblGradient;
			Button ^btnClassify;
			ComboBox ^cmbNumberFormat;
			Button ^btnShadedRelief;
			ToolStripMenuItem ^mnuDeadSea;
			ToolStripMenuItem ^mnuDesert;
			ToolStripMenuItem ^mnuFallLeaves;
			ToolStripMenuItem ^mnuGlaciers;
			ToolStripMenuItem ^mnuHighway;
			ToolStripMenuItem ^mnuMeadow;
			ToolStripMenuItem ^mnuSummerMountains;
			ToolStripMenuItem ^mnuValleyFires;
			Label ^lblDecimalCount;
			TextBox ^txtDecimalCount;
			ToolTip ^ttInfo;
			mwStatusStrip ^mwStatusStrip1;
			ToolStripStatusLabel ^statusText;
			ToolStripProgressBar ^statusProgressBar;
			TextBox ^txtOpacity;
			Label ^lblOpacity;
			CheckBox ^chkDrapeLayers;
			CheckBox ^chkSmooth;
			Label ^lblNumberFormat;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new ColorbreakEditor form
			/// </summary>
		public:
			virtual ~RasterSymbolizerDialog()
			{
				this->DisposeObject(true);
			}

		private protected:
			!RasterSymbolizerDialog()
			{
				this->DisposeObject(false);
			}

		public:
			RasterSymbolizerDialog();


			/// <summary>
			/// Loads this form with an existing rasterSymbolizer
			/// </summary>
			/// <param name="rasterSymbolizer">A Raster Symbolizer</param>
			RasterSymbolizerDialog(IRasterSymbolizer ^rasterSymbolizer);



		private:
			void Configure();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the raster symbolizer that should be displayed in this form.
			/// </summary>
		public:
			property IRasterSymbolizer ^RasterSymbolizer
			{
				IRasterSymbolizer ^get();
				void set(IRasterSymbolizer ^value);
			}

			#pragma endregion

			#pragma region Events

			/// <summary>
			/// Occurs when Changes have been applied to the colorscheme either through the ok button or 
			/// else by pressing the ApplyChanges button.
			/// </summary>
			event EventHandler<RasterSymbolizerArgs^> ^ChangesApplied;

			/// <summary>
			/// Fires the ChangesApplied event.
			/// </summary>
			virtual void OnChangesApplied();

			#pragma endregion

			#pragma region EventHandlers

		private:
			void cmbNumberFormat_SelectedIndexChanged(Object ^sender, EventArgs ^e);


			void mnuColorRamp_Click(Object ^sender, EventArgs ^e);

			void mnuEqualBreaks_Click(Object ^sender, EventArgs ^e);


			void mnuUniqueValues_Click(Object ^sender, EventArgs ^e);


			void txtOpacity_KeyPress(Object ^sender, KeyPressEventArgs ^e);


			void TryValidateOpacity();

			void txtOpacity_Validating(Object ^sender, CancelEventArgs ^e);

			void txtDecimalCount_Validating(Object ^sender, CancelEventArgs ^e);

			void txtDecimalCount_KeyPress(Object ^sender, KeyPressEventArgs ^e);

			void csvEditor_StatusUpdated(Object ^sender, EventArgs ^e);


			void txtDecimalCount_TextChanged(Object ^sender, EventArgs ^e);


			void chkComputeHillshade_CheckedChanged(Object ^sender, EventArgs ^e);

			void btnShadedRelief_Click(Object ^sender, EventArgs ^e);

			void frmRasterSymbolizer_Load(Object ^sender, EventArgs ^e);


			void btnApply_Click(Object ^sender, EventArgs ^e);


			void btnCancel_Click(Object ^sender, EventArgs ^e);

			void btnOK_Click(Object ^sender, EventArgs ^e);

			void csvEditor_DataChanged(Object ^sender, EventArgs ^e);

			void cmbGradientStyle_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			#pragma region Predefined Colorschemes

			void mnuDeadSea_Click(Object ^sender, EventArgs ^e);

			void mnuDesert_Click(Object ^sender, EventArgs ^e);

			void mnuFallLeaves_Click(Object ^sender, EventArgs ^e);

			void mnuGlaciers_Click(Object ^sender, EventArgs ^e);

			void mnuHighway_Click(Object ^sender, EventArgs ^e);

			void mnuMeadow_Click(Object ^sender, EventArgs ^e);

			void mnuSummerMountains_Click(Object ^sender, EventArgs ^e);

			void mnuValleyFires_Click(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region ToolStripButtons

			void tsbAdd_Click(Object ^sender, EventArgs ^e);

			void tsbOpen_Click(Object ^sender, EventArgs ^e);

			void tsbSave_Click(Object ^sender, EventArgs ^e);


			void tsbRemove_Click(Object ^sender, EventArgs ^e);

			void RemoveSelected();

			#pragma endregion

			#pragma region Wizard

			#pragma endregion

			#pragma endregion

			#pragma region Private Functions

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			/// <summary>
			/// Assigns the values form the symbolizer to the various combo-boxes and controls on this form.
			/// </summary>
			void DisplaySymbolizerValues();


			void ApplyChanges();

			/// <summary>
			/// This just enables the apply button
			/// </summary>
		protected:
			void OnDataChanged();

		private:
			void SetPrebuiltScheme(ColorSchemes ^scheme);

			void ShowStatus();

			bool ValidateOpacity();

			bool ValidateDecimalCount();

			#pragma endregion

			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			void pnlFooter_Click(Object ^sender, EventArgs ^e);

			void pnlHeader_Click(Object ^sender, EventArgs ^e);

			#pragma endregion

			void chkDrapeLayers_CheckedChanged(Object ^sender, EventArgs ^e);

			void chkSmooth_CheckedChanged(Object ^sender, EventArgs ^e);
		};
	}
}
