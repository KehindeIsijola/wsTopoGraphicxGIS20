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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/28/2009 4:21:06 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// DetailedLineSymbolDialog
		/// </summary>
		public ref class DetailedLineSymbolControl : UserControl
		{

			#pragma region Events

			/// <summary>
			/// Fires an event indicating that changes should be applied.
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			/// <summary>
			/// Occurs when the user clicks the AddToCustomSymbols button
			/// </summary>
			event EventHandler<LineSymbolizerEventArgs^> ^AddToCustomSymbols;

			#pragma endregion

			#pragma region Private Variables

		private:
			ComboBox ^cmbStrokeType;
			ILineSymbolizer ^_symbolizer;
			CheckBox ^chkSmoothing;
			GroupBox ^groupBox1;
			Label ^label1;
			Label ^lblScaleMode;
			ComboBox ^cmbScaleMode;
			TabControl ^tabStrokeProperties;
			TabPage ^tabDash;
			bool _ignoreChanges = false;
			Label ^label3;
			Label ^lblPreview;
			DashControl ^dashControl1;
			TabPage ^tabCartographic;
			DoubleBox ^dblWidthCartographic;
			LineJoinControl ^radLineJoin;
			Label ^lblStartCap;
			GroupBox ^grpCaps;
			ComboBox ^cmbEndCap;
			Label ^label4;
			ComboBox ^cmbStartCap;
			TabPage ^tabDecoration;
			GroupBox ^grpFlip;
			CheckBox ^chkFlipAll;
			GroupBox ^grpRotation;
			RadioButton ^radRotationFixed;
			RadioButton ^radRotationWithLine;
			CheckBox ^chkFlipFirst;
			Label ^lblNumberOfPositions;
			NumericUpDown ^nudDecorationCount;
			Button ^btnEdit;
			Label ^label6;
			Label ^lblDecorationPreview;
			StrokeCollectionControl ^ccStrokes;
			DecorationCollectionControl ^ccDecorations;
			DoubleBox ^dblOffset;
			ToolTip ^ttHelp;
			DoubleBox ^dblStrokeOffset;
			TabPage ^tabSimple;
			ComboBox ^cmbStrokeStyle;
			Label ^label2;
			DoubleBox ^dblWidth;
			RampSlider ^sldOpacityCartographic;
			Label ^lblOpacityCartographic;
			RampSlider ^sldOpacitySimple;
			ColorButton ^cbColorCartographic;
			Label ^lblColorCartographic;
			Label ^label9;
			ColorButton ^cbColorSimple;
			Label ^label5;
			ILineSymbolizer ^_original;



			/// <summary>
			/// Required designer variable.
			/// </summary>
			IContainer ^components;



			#pragma endregion


			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~DetailedLineSymbolControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!DetailedLineSymbolControl()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			void radLineJoin_ValueChanged(Object ^sender, EventArgs ^e);





			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DetailedLineSymbolDialog
			/// </summary>
		public:
			DetailedLineSymbolControl();

			/// <summary>
			/// Creates a new Detailed Line Symbol Dialog that displays a copy of the original,
			/// and when apply changes is pressed, will copy properties to the original.
			/// </summary>
			/// <param name="original">The current symbolizer being viewed on the map</param>
			DetailedLineSymbolControl(ILineSymbolizer ^original);

			/// <summary>
			/// This constructor shows a different symbolizer in the view from what is currently loaded on the map.
			/// If apply changes is clicked, the properties of the current symbolizer will be copied to the original.
			/// </summary>
			/// <param name="original">The symbolizer on the map</param>
			/// <param name="displayed">The symbolizer that defines the form setup</param>
			DetailedLineSymbolControl(ILineSymbolizer ^original, ILineSymbolizer ^displayed);



		private:
			void Configure();

			void cbColorSimple_ColorChanged(Object ^sender, EventArgs ^e);

			void cbColorCartographic_ColorChanged(Object ^sender, EventArgs ^e);

			void sldOpacityCartographic_ValueChanged(Object ^sender, EventArgs ^e);

			void sldOpacitySimple_ValueChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Updates the opacity of the simple/cartographic stroke
			/// </summary>
			/// <param name="value">THe floating point value to use for the opacity, where 0 is transparent and 1 is opaque</param>
			void UpdateOpacity(float value);

			void dblStrokeOffset_TextChanged(Object ^sender, EventArgs ^e);

			void dblOffset_TextChanged(Object ^sender, EventArgs ^e);

			void lblDecorationPreview_Paint(Object ^sender, PaintEventArgs ^e);

			void ccDecorations_ListChanged(Object ^sender, EventArgs ^e);

			void ccDecorations_SelectedItemChanged(Object ^sender, EventArgs ^e);

			void ccDecorations_AddClicked(Object ^sender, EventArgs ^e);


			void dblWidthCartographic_TextChanged(Object ^sender, EventArgs ^e);

			void LoadLineCaps();

			void dashControl1_PatternChanged(Object ^sender, EventArgs ^e);

			void ccStrokes_ListChanged(Object ^sender, EventArgs ^e);

			void lblPreview_Paint(Object ^sender, PaintEventArgs ^e);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Initializes the control by updating the symbolizer
			/// </summary>
			/// <param name="original"></param>
		public:
			void Initialize(ILineSymbolizer ^original);

			/// <summary>
			/// When the stroke is changed, this updates the controls to match it.
			/// </summary>
		private:
			void UpdateStrokeControls();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the current (copied) symbolizer or initializes this control to work with the
			/// specified symbolizer as the original.
			/// </summary>
		public:
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property ILineSymbolizer ^Symbolizer
			{
				ILineSymbolizer ^get();
				void set(ILineSymbolizer ^value);
			}


			#pragma endregion

			#pragma region Events

			#pragma endregion

			#pragma region  Protected Methods

			/// <summary>
			/// Forces the original to apply the changes to the new control
			/// </summary>
			void ApplyChanges();

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the AddtoCustomSymbols event
			/// </summary>
		protected:
			virtual void OnAddToCustomSymbols();

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
			void OnApplyChanges();


			#pragma endregion

			#pragma region Event Handlers

		private:
			void dblWidth_TextChanged(Object ^sender, EventArgs ^e);

			void UpdateWidth(double value);



			void SetColor(Color ^color);


			void ccStrokes_AddClicked(Object ^sender, EventArgs ^e);

			void ccStrokes_SelectedItemChanged(Object ^sender, EventArgs ^e);



			void UpdateDecorationControls();

			void cmbStrokeType_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void cmbScaleMode_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void chkSmoothing_CheckedChanged(Object ^sender, EventArgs ^e);





			void comboBox1_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void cmbStartCap_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void cmbEndCap_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void nudDecorationCount_ValueChanged(Object ^sender, EventArgs ^e);

			void chkFlipAll_CheckedChanged(Object ^sender, EventArgs ^e);

			void chkFlipFirst_CheckedChanged(Object ^sender, EventArgs ^e);

			void radRotationWithLine_CheckedChanged(Object ^sender, EventArgs ^e);

			void btnEdit_Click(Object ^sender, EventArgs ^e);

			void dpd_ChangesApplied(Object ^sender, EventArgs ^e);

			void btnAddToCustom_Click(Object ^sender, EventArgs ^e);



			#pragma endregion

			#pragma region Private Functions

			void UpdatePreview();

			void UpdatePreview(Graphics ^g);

			void UpdateDecorationPreview(Graphics ^g);

			#pragma endregion












		};
	}
}
