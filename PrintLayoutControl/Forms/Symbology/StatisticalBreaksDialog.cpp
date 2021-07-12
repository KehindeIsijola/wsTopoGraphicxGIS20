#include "StatisticalBreaksDialog.h"

using namespace System;
using namespace System::Data;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{
		namespace Symbology
		{

			void StatisticalBreaksDialog::InitializeComponent()
			{
				this->panel1 = gcnew System::Windows::Forms::Panel();
				this->btnOK = gcnew System::Windows::Forms::Button();
				this->btnCancel = gcnew System::Windows::Forms::Button();
				this->chkShowMean = gcnew System::Windows::Forms::CheckBox();
				this->chkShowStd = gcnew System::Windows::Forms::CheckBox();
				this->nudColumns = gcnew System::Windows::Forms::NumericUpDown();
				this->label1 = gcnew System::Windows::Forms::Label();
				this->chkLog = gcnew System::Windows::Forms::CheckBox();
				this->breakSliderGraph1 = gcnew TopoGraphicxGIS::Components->BreakSliderGraph();
				this->cmbInterval = gcnew System::Windows::Forms::ComboBox();
				this->label2 = gcnew System::Windows::Forms::Label();
				this->panel1->SuspendLayout();
				(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudColumns))->BeginInit();
				this->SuspendLayout();
				// 
				// panel1
				// 
				this->panel1->Controls->Add(this->btnOK);
				this->panel1->Controls->Add(this->btnCancel);
				this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
				this->panel1->Location = System::Drawing::Point(0, 468);
				this->panel1->Name = "panel1";
				this->panel1->Size = System::Drawing::Size(650, 41);
				this->panel1->TabIndex = 0;
				// 
				// btnOK
				// 
				this->btnOK->DialogResult = System::Windows::Forms::DialogResult::OK;
				this->btnOK->Location = System::Drawing::Point(498, 9);
				this->btnOK->Name = "btnOK";
				this->btnOK->Size = System::Drawing::Size(75, 23);
				this->btnOK->TabIndex = 1;
				this->btnOK->Text = "OK";
				this->btnOK->UseVisualStyleBackColor = true;
				// 
				// btnCancel
				// 
				this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnCancel->Location = System::Drawing::Point(563, 9);
				this->btnCancel->Name = "btnCancel";
				this->btnCancel->Size = System::Drawing::Size(75, 23);
				this->btnCancel->TabIndex = 0;
				this->btnCancel->Text = "Cancel";
				this->btnCancel->UseVisualStyleBackColor = true;
				// 
				// chkShowMean
				// 
				this->chkShowMean->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->chkShowMean->AutoSize = true;
				this->chkShowMean->Location = System::Drawing::Point(233, 433);
				this->chkShowMean->Name = "chkShowMean";
				this->chkShowMean->Size = System::Drawing::Size(83, 17);
				this->chkShowMean->TabIndex = 2;
				this->chkShowMean->Text = "Show Mean";
				this->chkShowMean->UseVisualStyleBackColor = true;
				this->chkShowMean->CheckedChanged += gcnew System::EventHandler(this, &StatisticalBreaksDialog::chkShowMean_CheckedChanged);
				// 
				// chkShowStd
				// 
				this->chkShowStd->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->chkShowStd->AutoSize = true;
				this->chkShowStd->Location = System::Drawing::Point(15, 433);
				this->chkShowStd->Name = "chkShowStd";
				this->chkShowStd->Size = System::Drawing::Size(147, 17);
				this->chkShowStd->TabIndex = 3;
				this->chkShowStd->Text = "Show Standard Deviation";
				this->chkShowStd->UseVisualStyleBackColor = true;
				this->chkShowStd->CheckedChanged += gcnew System::EventHandler(this, &StatisticalBreaksDialog::chkShowStd_CheckedChanged);
				// 
				// nudColumns
				// 
				this->nudColumns->Increment = System::Decimal(gcnew array<int>(4) {10, 0, 0, 0});
				this->nudColumns->Location = System::Drawing::Point(65, 65);
				this->nudColumns->Maximum = System::Decimal(gcnew array<int>(4) {1000, 0, 0, 0});
				this->nudColumns->Minimum = System::Decimal(gcnew array<int>(4) {10, 0, 0, 0});
				this->nudColumns->Name = "nudColumns";
				this->nudColumns->Size = System::Drawing::Size(67, 20);
				this->nudColumns->TabIndex = 4;
				this->nudColumns->Value = System::Decimal(gcnew array<int>(4) {100, 0, 0, 0});
				this->nudColumns->ValueChanged += gcnew System::EventHandler(this, &StatisticalBreaksDialog::nudColumns_ValueChanged);
				// 
				// label1
				// 
				this->label1->AutoSize = true;
				this->label1->Location = System::Drawing::Point(12, 65);
				this->label1->Name = "label1";
				this->label1->Size = System::Drawing::Size(47, 13);
				this->label1->TabIndex = 5;
				this->label1->Text = "Columns";
				// 
				// chkLog
				// 
				this->chkLog->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->chkLog->AutoSize = true;
				this->chkLog->Location = System::Drawing::Point(384, 431);
				this->chkLog->Name = "chkLog";
				this->chkLog->Size = System::Drawing::Size(74, 17);
				this->chkLog->TabIndex = 6;
				this->chkLog->Text = "Log Scale";
				this->chkLog->UseVisualStyleBackColor = true;
				this->chkLog->CheckedChanged += gcnew System::EventHandler(this, &StatisticalBreaksDialog::chkLog_CheckedChanged);
				// 
				// breakSliderGraph1
				// 
				this->breakSliderGraph1->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->breakSliderGraph1->BackColor = System::Drawing::Color::White;
				this->breakSliderGraph1->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
				this->breakSliderGraph1->BreakColor = System::Drawing::Color::Blue;
				this->breakSliderGraph1->BreakSelectedColor = System::Drawing::Color::Red;
				this->breakSliderGraph1->FontColor = System::Drawing::Color::Black;
				this->breakSliderGraph1->Location = System::Drawing::Point(12, 91);
				this->breakSliderGraph1->LogY = false;
				this->breakSliderGraph1->MaximumSampleSize = 10000;
				this->breakSliderGraph1->MinHeight = 20;
				this->breakSliderGraph1->Name = "breakSliderGraph1";
				this->breakSliderGraph1->NumColumns = 100;
				this->breakSliderGraph1->Scheme = nullptr;
				this->breakSliderGraph1->ShowMean = false;
				this->breakSliderGraph1->ShowStandardDeviation = false;
				this->breakSliderGraph1->Size = System::Drawing::Size(464, 334);
				this->breakSliderGraph1->TabIndex = 1;
				this->breakSliderGraph1->Text = "breakSliderGraph1";
				this->breakSliderGraph1->Title = nullptr;
				this->breakSliderGraph1->TitleColor = System::Drawing::Color::Black;
				this->breakSliderGraph1->TitleFont = gcnew System::Drawing::Font("Arial", 20.0F, System::Drawing::FontStyle::Bold);
				// 
				// cmbInterval
				// 
				this->cmbInterval->FormattingEnabled = true;
				this->cmbInterval->Location = System::Drawing::Point(102, 26);
				this->cmbInterval->Name = "cmbInterval";
				this->cmbInterval->Size = System::Drawing::Size(121, 21);
				this->cmbInterval->TabIndex = 7;
				this->cmbInterval->SelectedIndexChanged += gcnew System::EventHandler(this, &StatisticalBreaksDialog::cmbInterval_SelectedIndexChanged);
				// 
				// label2
				// 
				this->label2->AutoSize = true;
				this->label2->Location = System::Drawing::Point(12, 29);
				this->label2->Name = "label2";
				this->label2->Size = System::Drawing::Size(84, 13);
				this->label2->TabIndex = 8;
				this->label2->Text = "Interval Method:";
				// 
				// StatisticalBreaksDialog
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->ClientSize = System::Drawing::Size(650, 509);
				this->Controls->Add(this->label2);
				this->Controls->Add(this->cmbInterval);
				this->Controls->Add(this->chkLog);
				this->Controls->Add(this->label1);
				this->Controls->Add(this->nudColumns);
				this->Controls->Add(this->chkShowStd);
				this->Controls->Add(this->chkShowMean);
				this->Controls->Add(this->breakSliderGraph1);
				this->Controls->Add(this->panel1);
				this->Name = "StatisticalBreaksDialog";
				this->ShowIcon = false;
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = "Statistical Breaks";
				this->Load += gcnew System::EventHandler(this, &StatisticalBreaksDialog::StatisticalBreaksDialog_Load);
				this->panel1->ResumeLayout(false);
				(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudColumns))->EndInit();
				this->ResumeLayout(false);
				this->PerformLayout();

			}

			StatisticalBreaksDialog::StatisticalBreaksDialog()
			{
				InitializeComponent();
			}

			String ^StatisticalBreaksDialog::FieldName::get()
			{
				return breakSliderGraph1->Fieldname;
			}

			void StatisticalBreaksDialog::FieldName::set(String ^value)
			{
				breakSliderGraph1->Fieldname = value;
			}

			String ^StatisticalBreaksDialog::NormalizationField::get()
			{
				return breakSliderGraph1->NormalizationField;
			}

			void StatisticalBreaksDialog::NormalizationField::set(String ^value)
			{
				breakSliderGraph1->NormalizationField = value;
			}

			DataTable ^StatisticalBreaksDialog::Table::get()
			{
				return breakSliderGraph1->Table;
			}

			void StatisticalBreaksDialog::Table::set(DataTable ^value)
			{
				breakSliderGraph1->Table = value;
			}

			IFeatureScheme ^StatisticalBreaksDialog::Scheme::get()
			{
				return breakSliderGraph1->Scheme;
			}

			void StatisticalBreaksDialog::Scheme::set(IFeatureScheme ^value)
			{
				breakSliderGraph1->Scheme = value;
			}

			String ^StatisticalBreaksDialog::Title::get()
			{
				return breakSliderGraph1->Title;
			}

			void StatisticalBreaksDialog::Title::set(String ^value)
			{
				breakSliderGraph1->Title = value;
			}

			void StatisticalBreaksDialog::DisposeObject(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void StatisticalBreaksDialog::chkShowStd_CheckedChanged(Object ^sender, EventArgs ^e)
			{
				breakSliderGraph1->ShowStandardDeviation = chkShowStd->Checked;
			}

			void StatisticalBreaksDialog::chkShowMean_CheckedChanged(Object ^sender, EventArgs ^e)
			{
				breakSliderGraph1->ShowMean = chkShowMean->Checked;
			}

			void StatisticalBreaksDialog::nudColumns_ValueChanged(Object ^sender, EventArgs ^e)
			{
				breakSliderGraph1->NumColumns = safe_cast<int>(nudColumns->Value);
			}

			void StatisticalBreaksDialog::chkLog_CheckedChanged(Object ^sender, EventArgs ^e)
			{
				breakSliderGraph1->LogY = chkLog->Checked;
			}

			void StatisticalBreaksDialog::StatisticalBreaksDialog_Load(Object ^sender, EventArgs ^e)
			{
				Array ^methods = Enum::GetValues(IntervalMethods::typeid);
				cmbInterval->Items->Clear();
				for each (Object ^method in methods)
				{
					cmbInterval->Items->Add(method);
				}
				cmbInterval->SelectedItem = IntervalMethods::EqualInterval;

			}

			void StatisticalBreaksDialog::cmbInterval_SelectedIndexChanged(Object ^sender, EventArgs ^e)
			{
				breakSliderGraph1->IntervalMethod = (safe_cast<IntervalMethods^>(cmbInterval->SelectedItem));
				breakSliderGraph1->ResetBreaks();
				breakSliderGraph1->Invalidate();
			}
		}
	}
}
