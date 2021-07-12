//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "LabelSetup.h"

using namespace MapWindow::Components;
using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		void LabelSetup::InitializeComponent()
		{
			this->components = new System::ComponentModel::Container();
			System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(LabelSetup::typeid);
			this->cmdOK = new System::Windows::Forms::Button();
			this->cmdCancel = new System::Windows::Forms::Button();
			this->cmdApply = new System::Windows::Forms::Button();
			this->lblHelp = new System::Windows::Forms::Label();
			this->panel1 = new System::Windows::Forms::Panel();
			this->ttLabelSetup = new System::Windows::Forms::ToolTip(this->components);
			this->cmbPriorityField = new System::Windows::Forms::ComboBox();
			this->chkPreventCollision = new System::Windows::Forms::CheckBox();
			this->chkPrioritizeLow = new System::Windows::Forms::CheckBox();
			this->splitContainer1 = new System::Windows::Forms::SplitContainer();
			this->lbCategories = new System::Windows::Forms::ListBox();
			this->panel3 = new System::Windows::Forms::Panel();
			this->btnCategoryDown = new System::Windows::Forms::Button();
			this->btnCategoryUp = new System::Windows::Forms::Button();
			this->btnSubtract = new System::Windows::Forms::Button();
			this->btnAdd = new System::Windows::Forms::Button();
			this->panel2 = new System::Windows::Forms::Panel();
			this->lblSymbolGroups = new System::Windows::Forms::Label();
			this->tabs = new System::Windows::Forms::TabControl();
			this->tabExpression = new System::Windows::Forms::TabPage();
			this->sqlExpression = new MapWindow::Components->SQLQueryControl();
			this->tabBasic = new System::Windows::Forms::TabPage();
			this->lblPriorityField = new System::Windows::Forms::Label();
			this->gpbBorderColor = new System::Windows::Forms::GroupBox();
			this->chkBorder = new System::Windows::Forms::CheckBox();
			this->sldBorderOpacity = new MapWindow::Components->RampSlider();
			this->cbBorderColor = new MapWindow::Components->ColorButton();
			this->gpbFont = new System::Windows::Forms::GroupBox();
			this->lblFontColor = new System::Windows::Forms::Label();
			this->sldFontOpacity = new MapWindow::Components->RampSlider();
			this->cbFontColor = new MapWindow::Components->ColorButton();
			this->cmbStyle = new System::Windows::Forms::ComboBox();
			this->lblFamily = new System::Windows::Forms::Label();
			this->label2 = new System::Windows::Forms::Label();
			this->cmbSize = new System::Windows::Forms::ComboBox();
			this->label1 = new System::Windows::Forms::Label();
			this->ffcFamilyName = new MapWindow::Components->FontFamilyControl();
			this->lblPreview = new System::Windows::Forms::Label();
			this->gpbBackgroundColor = new System::Windows::Forms::GroupBox();
			this->sldBackgroundOpacity = new MapWindow::Components->RampSlider();
			this->cbBackgroundColor = new MapWindow::Components->ColorButton();
			this->chkBackgroundColor = new System::Windows::Forms::CheckBox();
			this->tabAdvanced = new System::Windows::Forms::TabPage();
			this->labelAlignmentControl1 = new MapWindow::Components->LabelAlignmentControl();
			this->grpOffset = new System::Windows::Forms::GroupBox();
			this->nudYOffset = new System::Windows::Forms::NumericUpDown();
			this->label11 = new System::Windows::Forms::Label();
			this->label12 = new System::Windows::Forms::Label();
			this->nudXOffset = new System::Windows::Forms::NumericUpDown();
			this->label10 = new System::Windows::Forms::Label();
			this->chkHalo = new System::Windows::Forms::CheckBox();
			this->chkShadow = new System::Windows::Forms::CheckBox();
			this->label5 = new System::Windows::Forms::Label();
			this->label4 = new System::Windows::Forms::Label();
			this->label3 = new System::Windows::Forms::Label();
			this->cmbAlignment = new System::Windows::Forms::ComboBox();
			this->cmbLabelingMethod = new System::Windows::Forms::ComboBox();
			this->cmbLabelParts = new System::Windows::Forms::ComboBox();
			this->groupBox1 = new System::Windows::Forms::GroupBox();
			this->clrHalo = new MapWindow::Components->ColorBox();
			this->gpbUseLabelShadow = new System::Windows::Forms::GroupBox();
			this->UpDownShadowOffsetY = new System::Windows::Forms::NumericUpDown();
			this->label9 = new System::Windows::Forms::Label();
			this->label8 = new System::Windows::Forms::Label();
			this->label7 = new System::Windows::Forms::Label();
			this->UpDownShadowOffsetX = new System::Windows::Forms::NumericUpDown();
			this->sliderOpacityShadow = new MapWindow::Components->RampSlider();
			this->label6 = new System::Windows::Forms::Label();
			this->colorButtonShadow = new MapWindow::Components->ColorButton();
			this->tabMembers = new System::Windows::Forms::TabPage();
			this->sqlMembers = new MapWindow::Components->SQLQueryControl();
			this->panel1->SuspendLayout();
			this->splitContainer1->Panel1.SuspendLayout();
			this->splitContainer1->Panel2.SuspendLayout();
			this->splitContainer1->SuspendLayout();
			this->panel3->SuspendLayout();
			this->panel2->SuspendLayout();
			this->tabs->SuspendLayout();
			this->tabExpression->SuspendLayout();
			this->tabBasic->SuspendLayout();
			this->gpbBorderColor->SuspendLayout();
			this->gpbFont->SuspendLayout();
			this->gpbBackgroundColor->SuspendLayout();
			this->tabAdvanced->SuspendLayout();
			this->grpOffset->SuspendLayout();
			(static_cast<System::ComponentModel::ISupportInitialize*>(this->nudYOffset))->BeginInit();
			(static_cast<System::ComponentModel::ISupportInitialize*>(this->nudXOffset))->BeginInit();
			this->groupBox1->SuspendLayout();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
