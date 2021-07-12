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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/12/2009 9:49:40 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// DetailedPointSymbolDialog
		/// </summary>
		public ref class DetailedPointSymbolControl : UserControl
		{
			#pragma region Events

			/// <summary>
			/// Occurs whenever the apply changes button is clicked, or else when the ok button is clicked.
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			/// <summary>
			/// Occurs when the add to custom symbols button is pressed.
			/// </summary>
			event EventHandler<PointSymbolizerEventArgs^> ^AddToCustomSymbols;

			#pragma endregion

			#pragma region Private Variables

		private:
			SymbolCollectionControl ^ccSymbols;
			GroupBox ^groupBox1;
			Label ^label3;
			Label ^lblPreview;
			Label ^lblScaleMode;
			ComboBox ^cmbScaleMode;
			CheckBox ^chkSmoothing;
			Label ^lblSymbolType;
			ComboBox ^cmbSymbolType;
			Label ^label10;
			GroupBox ^groupBox6;
			DoubleBox ^doubleBox7;
			DoubleBox ^doubleBox8;
			DoubleBox ^doubleBox9;
			GroupBox ^groupBox7;
			DoubleBox ^doubleBox10;
			DoubleBox ^doubleBox11;
			ComboBox ^cmbUnits;
			Label ^lblUnits;


			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			IPointSymbolizer ^_symbolizer;
			IPointSymbolizer ^_original;
			bool _ignoreChanges = false;
			Button ^btnAddToCustom;
			TabPage ^tabPicture;
			Label ^lblImageOpacity;
			GroupBox ^grpOutlinePicture;
			ColorButton ^cbOutlineColorPicture;
			RampSlider ^sldOutlineOpacityPicture;
			Label ^lblOutlineColorPicture;
			DoubleBox ^dbxOutlineWidthPicture;
			CheckBox ^chkUseOutlinePicture;
			Button ^btnBrowseImage;
			TextBox ^txtImageFilename;
			Label ^lblImage;
			RampSlider ^sldImageOpacity;
			TabPage ^tabCharacter;
			Label ^lblColorCharacter;
			TextBox ^txtUnicode;
			Label ^lblUnicode;
			Label ^lblFontFamily;
			ColorButton ^cbColorCharacter;
			RampSlider ^sldOpacityCharacter;
			CharacterControl ^charCharacter;
			FontFamilyControl ^cmbFontFamilly;
			TabPage ^tabSimple;
			GroupBox ^grpPlacement;
			GroupBox ^grpOffset;
			DoubleBox ^dbxOffsetX;
			DoubleBox ^dbxOffsetY;
			AngleControl ^angleControl;
			SizeControl ^sizeControl;
			GroupBox ^groupBox2;
			ColorButton ^cbOutlineColor;
			RampSlider ^sldOutlineOpacity;
			Label ^lblOutlineColor;
			DoubleBox ^dbxOutlineWidth;
			CheckBox ^chkUseOutline;
			ComboBox ^cmbPointShape;
			Label ^label2;
			Label ^lblColorSimple;
			ColorButton ^cbColorSimple;
			RampSlider ^sldOpacitySimple;
			TabControl ^tabSymbolProperties;
			bool _disableUnitWarning = false;

			#pragma endregion


			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~DetailedPointSymbolControl()
			{
				this->DisposeObject(true);
			}

		private protected:
			!DetailedPointSymbolControl()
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
			DetailedPointSymbolControl();

			/// <summary>
			/// Creates a new DetailedPointSymbolDialog that will update the specified original symbol
			/// by copying the new aspects to it only if the Apply Changes, or Ok buttons are used.
			/// </summary>
			/// <param name="original">The original IPointSymbolizer to modify.</param>
			DetailedPointSymbolControl(IPointSymbolizer ^original);




		private:
			void Configure();








			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Resets the existing control with the new symbolizer
			/// </summary>
			/// <param name="original"></param>
		public:
			void Initialize(IPointSymbolizer ^original);

			/// <summary>
			/// Applies the specified changes
			/// </summary>
			void ApplyChanges();



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the current (copied) symbolizer or initializes this control to work with the
			/// specified symbolizer as the original.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IPointSymbolizer ^Symbolizer
			{
				IPointSymbolizer ^get();
				void set(IPointSymbolizer ^value);
			}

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
			/// Fires the AddtoCustomSymbols event
			/// </summary>
			virtual void OnAddToCustomSymbols();


			#pragma endregion


			#pragma region Event Handlers

			#pragma region Dialog Buttons



			#pragma endregion

			#pragma region General

		private:
			void ccSymbols_AddClicked(Object ^sender, EventArgs ^e);

			void ccSymbols_SelectedItemChanged(Object ^sender, EventArgs ^e);



			void ccSymbols_ListChanged(Object ^sender, EventArgs ^e);


			void charCharacter_PopupClicked(Object ^sender, EventArgs ^e);







			void lblPreview_Paint(Object ^sender, PaintEventArgs ^e);

			void cmbUnits_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void chkSmoothing_CheckedChanged(Object ^sender, EventArgs ^e);

			void cmbScaleMode_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void cmbSymbolType_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void cmbPointShape_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void cbColorSimple_ColorChanged(Object ^sender, EventArgs ^e);

			void sldOpacitySimple_ValueChanged(Object ^sender, EventArgs ^e);

			void chkUseOutline_CheckedChanged(Object ^sender, EventArgs ^e);





			void sizeControlSimple_SelectedSizeChanged(Object ^sender, EventArgs ^e);


			void dbxOutlineWidth_TextChanged(Object ^sender, EventArgs ^e);

			void cbOutlineColor_ColorChanged(Object ^sender, EventArgs ^e);

			void sldOutlineOpacity_ValueChanged(Object ^sender, EventArgs ^e);

			void angleControlSimple_AngleChanged(Object ^sender, EventArgs ^e);

			void cbColorCharacter_ColorChanged(Object ^sender, EventArgs ^e);

			void sldOpacityCharacter_ValueChanged(Object ^sender, EventArgs ^e);

			void cmbFontFamilly_SelectedItemChanged(Object ^sender, EventArgs ^e);


			void dbxOffsetXSimple_TextChanged(Object ^sender, EventArgs ^e);

			void dbxOffsetYSimple_TextChanged(Object ^sender, EventArgs ^e);



			void btnBrowseImage_Click(Object ^sender, EventArgs ^e);









			void chkUseOutlinePicture_CheckedChanged(Object ^sender, EventArgs ^e);

			void dbxOutlineWidthPicture_TextChanged(Object ^sender, EventArgs ^e);

			void cbOutlineColorPicture_ColorChanged(Object ^sender, EventArgs ^e);

			void sldOutlineOpacityPicture_ValueChanged(Object ^sender, EventArgs ^e);

			void sldImageOpacity_ValueChanged(Object ^sender, EventArgs ^e);

			void btnAddToCustom_Click(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma endregion

			#pragma region Private Functions

			void UpdateSymbolControls();

			void UpdateCharacterSymbolControls(ICharacterSymbol ^cs);

			void UpdateSimpleSymbolControls(ISimpleSymbol ^ss);

			void UpdatePictureSymbolControls(IPictureSymbol ^ps);

			void UpdatePreview(Graphics ^g);

			void UpdatePreview();


			#pragma endregion



		};
	}
}
