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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/19/2009 2:56:10 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// DetailedPolygonSymbolDialog
		/// </summary>
		public ref class DetailedPolygonSymbolControl : UserControl
		{
			#pragma region Events

			/// <summary>
			/// Occurs whenever the apply changes button is clicked, or else when the ok button is clicked.
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			/// <summary>
			/// Occurs when the the Add To Custom Symbols button is clicked 
			/// </summary>
			event EventHandler<PolygonSymbolizerEventArgs^> ^AddToCustomSymbols;
			#pragma endregion


			#pragma region Private Variables

		private:
			PatternCollectionControl ^ccPatterns;
			GroupBox ^groupBox1;
			ComboBox ^cmbUnits;
			Label ^lblUnits;
			Label ^label3;
			Label ^lblPreview;
			Label ^lblScaleMode;
			ComboBox ^cmbScaleMode;
			CheckBox ^chkSmoothing;
			Label ^lblPatternType;
			ComboBox ^cmbPatternType;
			TabControl ^tabPatternProperties;
			TabPage ^tabSimple;
			Label ^lblColorSimple;
			ColorButton ^cbColorSimple;
			RampSlider ^sldOpacitySimple;


			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			IPolygonSymbolizer ^_original;
			IPolygonSymbolizer ^_symbolizer;
			bool _ignoreChanges = false;
			Button ^btnAddToCustom;
			TabPage ^tabPicture;
			Label ^label4;
			Label ^lblTileMode;
			ComboBox ^cmbTileMode;
			Button ^btnLoadImage;
			TextBox ^txtImage;
			AngleControl ^angTileAngle;
			DoubleBox ^dbxScaleY;
			DoubleBox ^dbxScaleX;
			TabPage ^tabGradient;
			Label ^lblEndColor;
			Label ^lblStartColor;
			OutlineControl ^ocOutline;
			AngleControl ^angGradientAngle;
			ComboBox ^cmbGradientType;
			Tools::Modeler ^modeler1;
			GradientControl ^sliderGradient;
			TabPage ^tabHatch;
			RampSlider ^hatchForeOpacity;
			ColorButton ^hatchForeColor;
			Label ^label2;
			RampSlider ^hatchBackOpacity;
			ColorButton ^hatchBackColor;
			Label ^label1;
			Label ^lblHatchStyle;
			ComboBox ^cmbHatchStyle;
			HelpProvider ^helpProvider1;
			bool _disableUnitWarning = false;


			#pragma endregion


			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~DetailedPolygonSymbolControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!DetailedPolygonSymbolControl()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CollectionPropertyGrid
			/// </summary>
		public:
			DetailedPolygonSymbolControl();

			/// <summary>
			/// Creates a new dialog where the properties displayed on the form are a duplicate of the original properties,
			/// and those properties will be copied back to the original on an apply changes or an ok click.
			/// </summary>
			/// <param name="original"></param>
			DetailedPolygonSymbolControl(IPolygonSymbolizer ^original);




		private:
			void Configure();

			void ocOutline_ChangesApplied(Object ^sender, EventArgs ^e);

			void lblPreview_Paint(Object ^sender, PaintEventArgs ^e);



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Assigns the original symbolizer to this control
			/// </summary>
			/// <param name="original">The polygon symbolizer to modify.</param>
		public:
			void Initialize(IPolygonSymbolizer ^original);

			/// <summary>
			/// Forces the current settings to be written back to the original symbolizer
			/// </summary>
			void ApplyChanges();

			#pragma endregion

			#pragma region Properties

			#pragma endregion

			#pragma region Events

			#pragma endregion


			#pragma region Protected Methods

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
		protected:
			virtual void OnApplyChanges();

			/// <summary>
			/// Fires the AddToCustomSymbols event
			/// </summary>
			virtual void OnAddToCustomSymbols();



			#pragma endregion

			#pragma region Private Functions

		private:
			void UpdatePatternControls();

			void UpdateGradientPatternControls(IGradientPattern ^pattern);

			void UpdatePicturePatternControls(IPicturePattern ^pattern);

			void UpdateSimplePatternControls(ISimplePattern ^pattern);

			void UpdateHatchPatternControls(IHatchPattern ^pattern);

			void UpdatePreview(Graphics ^g);

			void UpdatePreview();

			#pragma endregion

			#pragma region Event Handlers



			void ccPatterns_AddClicked(Object ^sender, EventArgs ^e);


			void ccPatterns_SelectedItemChanged(Object ^sender, EventArgs ^e);






			void cmbScaleMode_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void chkSmoothing_CheckedChanged(Object ^sender, EventArgs ^e);

			void cmbUnits_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void cbColorSimple_ColorChanged(Object ^sender, EventArgs ^e);

			void sldOpacitySimple_ValueChanged(Object ^sender, EventArgs ^e);



			void btnAddToCustom_Click(Object ^sender, EventArgs ^e);

			void cmbPatternType_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void btnLoadImage_Click(Object ^sender, EventArgs ^e);





			void cmbTileMode_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void angTileAngle_AngleChanged(Object ^sender, EventArgs ^e);

			void dbxScaleX_TextChanged(Object ^sender, EventArgs ^e);

			void dbxScaleY_TextChanged(Object ^sender, EventArgs ^e);


			#pragma endregion



			void ocOutline_OutlineChanged(Object ^sender, EventArgs ^e);

			void angGradientAngle_AngleChanged(Object ^sender, EventArgs ^e);

			void cmbGradientType_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void sliderGradient_GradientChanging(Object ^sender, EventArgs ^e);

			void hatchForeColor_ColorChanged(Object ^sender, EventArgs ^e);

			void hatchBackColor_ColorChanged(Object ^sender, EventArgs ^e);

			void hatchForeOpacity_ValueChanged(Object ^sender, EventArgs ^e);

			void hatchBackOpacity_ValueChanged(Object ^sender, EventArgs ^e);

			void ccPatterns_Load(Object ^sender, EventArgs ^e);

			void cmbHatchStyle_SelectedIndexChanged(Object ^sender, EventArgs ^e);

		};
	}
}
