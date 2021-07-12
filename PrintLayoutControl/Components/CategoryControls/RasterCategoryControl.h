#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class TabColorControl; } }
namespace TopoGraphicxGIS { namespace Components { ref class BreakSliderGraph; } }
namespace TopoGraphicxGIS { namespace Components { ref class mwProgressBar; } }
namespace TopoGraphicxGIS { namespace Components { ref class AngleControl; } }
namespace TopoGraphicxGIS { namespace Components { ref class DoubleBox; } }
namespace TopoGraphicxGIS { namespace Components { ref class BreakSliderEventArgs; } }
namespace TopoGraphicxGIS { namespace Components { ref class ColorRangeEventArgs; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Components.CategoriesViewer.dll Alpha
// Description:  The basic module for TopoGraphicxGIS.Components.CategoriesViewer version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.Components.CategoriesViewer.dll version 6.0
//
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/14/2009 4:13:28 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// Dialog for the 'unique values' feature symbol classification scheme
		/// </summary>
		[ToolboxBitmap(RasterCategoryControl::typeid, "UserControl.ico")]
		public ref class RasterCategoryControl : UserControl
		{
			#pragma region Events

			/// <summary>
			/// Occurs when the apply changes option has been triggered.
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			#pragma endregion

			#pragma region Private Variables


			//the original scheme which is modified only after clicking 'Apply'
		private:
			IRasterLayer ^_originalLayer;

			//the local copy of the scheme
			IRasterLayer ^_newLayer;

			//the attribute data table
			IRaster ^_raster;
			IRasterSymbolizer ^_symbolizer;
			IColorScheme ^_newScheme;
			DataGridView ^dgvCategories;
			DataGridViewImageColumn ^dataGridViewImageColumn1;
			Button ^cmdRefresh;
			ToolTip ^ttHelp;
			IContainer ^components;
			Button ^btnRamp;
			NumericUpDown ^nudCategoryCount;
			Label ^lblBreaks;
			TabControl ^tabScheme;
			Label ^label2;
			ComboBox ^cmbInterval;
			DataGridView ^dgvStatistics;
			DataGridViewTextBoxColumn ^Stat;
			DataGridViewTextBoxColumn ^Value;
			TabPage ^tabStatistics;
			Button ^btnAdd;
			Button ^btnDelete;
			bool _ignoreRefresh = false;
			SQLExpressionDialog ^_expressionDialog = gcnew SQLExpressionDialog();
			NumericUpDown ^nudSigFig;
			Label ^lblSigFig;
			Label ^label1;
			ComboBox ^cmbIntervalSnapping;
			bool _ignoreValidation = false;
			Timer ^_cleanupTimer;
			int _activeCategoryIndex = 0;
			bool _ignoreEnter = false;
			double _minimum = 0;
			TabColorControl ^tccColorRange;
			TabPage ^tabGraph;
			CheckBox ^chkLog;
			CheckBox ^chkShowStd;
			CheckBox ^chkShowMean;
			BreakSliderGraph ^breakSliderGraph1;
			Label ^lblColumns;
			NumericUpDown ^nudColumns;
			DataGridViewImageColumn ^colSymbol;
			DataGridViewTextBoxColumn ^colValues;
			DataGridViewTextBoxColumn ^colLegendText;
			DataGridViewTextBoxColumn ^colCount;
			Button ^btnQuick;
			double _maximum = 0;
			mwProgressBar ^mwProgressBar1;
			CheckBox ^chkHillshade;
			Button ^btnShadedRelief;
			System::Windows::Forms::ContextMenu ^_quickSchemes;
			GroupBox ^groupBox1;
			AngleControl ^angLightDirection;
			DoubleBox ^dbxElevationFactor;
			PropertyDialog ^_shadedReliefDialog;
			TabColorDialog ^_tabColorDialog;
			int _dblClickEditIndex = 0;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates an empty FeatureCategoryControl without specifying any particular layer to use
			/// </summary>
		public:
			virtual ~RasterCategoryControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!RasterCategoryControl()
			{
				this->DisposeObject(false);
			}

		public:
			RasterCategoryControl();

			/// <summary>
			/// Creates a new instance of the unique values category table
			/// </summary>
			/// <param name="layer">The feature set that is used</param>
			RasterCategoryControl(IRasterLayer ^layer);


			/// <summary>
			/// Handles the mouse whell, allowing the breakSldierGraph to zoom in or out.
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseWheel(MouseEventArgs ^e) override;

		private:
			void Configure();



			void dgvCategories_MouseDown(Object ^sender, MouseEventArgs ^e);



			void _cleanupTimer_Tick(Object ^sender, EventArgs ^e);

			void breakSliderGraph1_SliderSelected(Object ^sender, BreakSliderEventArgs ^e);

			void dgvCategories_CellValidated(Object ^sender, DataGridViewCellEventArgs ^e);



			void dgvCategories_SelectionChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Sets up the table to work with the specified layer
			/// </summary>
			/// <param name="layer"></param>
		public:
			void Initialize(IRasterLayer ^layer);



			#pragma endregion


			#pragma region Methods








			/// <summary>
			/// Updates the table using the unique values
			/// </summary>
		private:
			void UpdateTable();



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the Maximum value currently displayed in the graph.
			/// </summary>
		public:
			property double Maximum
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the Minimum value currently displayed in the graph.
			/// </summary>
			property double Minimum
			{
				double get();
				void set(double value);
			}


			#pragma endregion

			#pragma region Event Handlers

			/// <summary>
			/// Fires the apply changes situation externally, forcing the table to 
			/// write its values to the original layer.
			/// </summary>
			void ApplyChanges();

			/// <summary>
			/// Applies the changes that have been specified in this control
			/// </summary>
		protected:
			virtual void OnApplyChanges();





		private:
			void RefreshValues();

			/// <summary>
			/// When the user double clicks the cell then we should display the detailed
			/// symbology dialog
			/// </summary>
			void dgvCategories_CellDoubleClick(Object ^sender, DataGridViewCellEventArgs ^e);

			void _tabColorDialog_ChangesApplied(Object ^sender, EventArgs ^e);


			/// <summary>
			/// When the cell is formatted
			/// </summary>
			void dgvCategories_CellFormatting(Object ^sender, DataGridViewCellFormattingEventArgs ^e);

			#pragma endregion

			#pragma region Windows Form Designer generated code

			void InitializeComponent();

			#pragma endregion



			void cmdRefresh_Click(Object ^sender, EventArgs ^e);

			void btnRamp_Click(Object ^sender, EventArgs ^e);

			void GetSettings();

			void SetSettings();

			void UpdateStatistics(bool clear);

			void nudCategoryCount_ValueChanged(Object ^sender, EventArgs ^e);

			void chkLog_CheckedChanged(Object ^sender, EventArgs ^e);

			void chkShowMean_CheckedChanged(Object ^sender, EventArgs ^e);

			void chkShowStd_CheckedChanged(Object ^sender, EventArgs ^e);

			void cmbInterval_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void breakSliderGraph1_SliderMoved(Object ^sender, BreakSliderEventArgs ^e);

			void nudColumns_ValueChanged(Object ^sender, EventArgs ^e);

			void btnAdd_Click(Object ^sender, EventArgs ^e);




			void btnDelete_Click(Object ^sender, EventArgs ^e);

			void btnUp_Click(Object ^sender, EventArgs ^e);

			void btnDown_Click(Object ^sender, EventArgs ^e);

			void nudSigFig_ValueChanged(Object ^sender, EventArgs ^e);

			void cmbIntervalSnapping_SelectedIndexChanged(Object ^sender, EventArgs ^e);




			/// <summary>
			/// Handles disposing unmanaged memory
			/// </summary>
			/// <param name="disposing">The disposed item</param>
			void DisposeObject(bool disposing);

			void tccColorRange_ColorChanged(Object ^sender, ColorRangeEventArgs ^e);

			void btnQuick_Click(Object ^sender, EventArgs ^e);

			void QuickSchemeClicked(Object ^sender, EventArgs ^e);

			void chkHillshade_CheckedChanged(Object ^sender, EventArgs ^e);

			void btnShadedRelief_Click(Object ^sender, EventArgs ^e);

			void PropertyDialog_ChangesApplied(Object ^sender, EventArgs ^e);

			void angLightDirection_AngleChanged(Object ^sender, EventArgs ^e);

			void dbxElevationFactor_TextChanged(Object ^sender, EventArgs ^e);

			void dbxElevationFactor_TextChanged_1(Object ^sender, EventArgs ^e);














		};
	}
}
