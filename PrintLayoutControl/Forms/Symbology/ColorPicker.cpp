#include "ColorPicker.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		ColorPicker::ColorPicker()
		{
			InitializeComponent();
			_rasterCategory = nullptr; // this will be reset afterwards, but clear it in case we aren't calling with info.
			dialogButtons1->OkClicked += BtnOkClick;
			dialogButtons1->CancelClicked += BtnCancelClick;
			lblPreview->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &ColorPicker::LblPreviewPaint);
			grdSlider->GradientChanged += GrdSliderGradientChanged;

		}

		void ColorPicker::GrdSliderGradientChanged(Object ^sender, EventArgs ^e)
		{
			lblPreview->Invalidate();
		}

		ColorPicker::ColorPicker(IColorCategory ^rasterCategory) : ColorPicker()
		{
			grdSlider->MinimumColor = rasterCategory->LowColor;
			grdSlider->MaximumColor = rasterCategory->HighColor;
			_rasterCategory = rasterCategory;
			lblPreview->Invalidate();
		}

		ColorPicker::ColorPicker(Color startColor, Color endColor) : ColorPicker()
		{
			grdSlider->MinimumColor = startColor;
			grdSlider->MaximumColor = endColor;
			_rasterCategory = nullptr;
			lblPreview->Invalidate();
		}

		void ColorPicker::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(ColorPicker::typeid);
			this->grpPreview = gcnew System::Windows::Forms::GroupBox();
			this->lblPreview = gcnew System::Windows::Forms::Label();
			this->dialogButtons1 = gcnew TopoGraphicxGIS::Components->DialogButtons();
			this->grdSlider = gcnew TopoGraphicxGIS::Components->GradientControl();
			this->mwStatusStrip1 = gcnew TopoGraphicxGIS::Components->mwStatusStrip();
			this->statusText = gcnew System::Windows::Forms::ToolStripStatusLabel();
			this->statusProgress = gcnew System::Windows::Forms::ToolStripProgressBar();
			this->tableLayoutPanel1 = gcnew System::Windows::Forms::TableLayoutPanel();
			this->helpProvider1 = gcnew System::Windows::Forms::HelpProvider();
			this->grpPreview->SuspendLayout();
			this->mwStatusStrip1->SuspendLayout();
			this->tableLayoutPanel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// grpPreview
			// 
			this->grpPreview->Anchor = System::Windows::Forms::AnchorStyles::None;
			this->grpPreview->Controls->Add(this->lblPreview);
			this->grpPreview->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->helpProvider1->SetHelpString(this->grpPreview, "This displays a preview of the selected colors");
			this->grpPreview->Location = System::Drawing::Point(37, 3);
			this->grpPreview->Name = "grpPreview";
			this->helpProvider1->SetShowHelp(this->grpPreview, true);
			this->grpPreview->Size = System::Drawing::Size(185, 78);
			this->grpPreview->TabIndex = 3;
			this->grpPreview->TabStop = false;
			this->grpPreview->Text = "Preview";
			// 
			// lblPreview
			// 
			this->lblPreview->BackColor = System::Drawing::Color::White;
			this->lblPreview->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblPreview->Location = System::Drawing::Point(15, 26);
			this->lblPreview->Name = "lblPreview";
			this->lblPreview->Size = System::Drawing::Size(154, 38);
			this->lblPreview->TabIndex = 0;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Anchor = System::Windows::Forms::AnchorStyles::None;
			this->dialogButtons1->AutoSize = true;
			this->dialogButtons1->Location = System::Drawing::Point(8, 197);
			this->dialogButtons1->Name = "dialogButtons1";
			this->dialogButtons1->Size = System::Drawing::Size(244, 30);
			this->dialogButtons1->TabIndex = 9;
			// 
			// grdSlider
			// 
			this->grdSlider->Anchor = System::Windows::Forms::AnchorStyles::None;
			this->grdSlider->AutoSize = true;
			this->grdSlider->EndValue = 0.8F;
			this->helpProvider1->SetHelpString(this->grdSlider, "Specify the starting and ending colors of the gradient by sliding the two bars le" + "ft and right");
			this->grdSlider->Location = System::Drawing::Point(28, 87);
			this->grdSlider->MaximumColor = System::Drawing::Color::Blue;
			this->grdSlider->MinimumColor = System::Drawing::Color::Lime;
			this->grdSlider->Name = "grdSlider";
			this->helpProvider1->SetShowHelp(this->grdSlider, true);
			this->grdSlider->Size = System::Drawing::Size(203, 103);
			this->grdSlider->SlidersEnabled = true;
			this->grdSlider->StartValue = 0.2F;
			this->grdSlider->TabIndex = 8;
			// 
			// mwStatusStrip1
			// 
			this->mwStatusStrip1->Items->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(2) {this->statusText, this->statusProgress});
			this->mwStatusStrip1->Location = System::Drawing::Point(0, 232);
			this->mwStatusStrip1->Name = "mwStatusStrip1";
			this->mwStatusStrip1->Size = System::Drawing::Size(260, 22);
			this->mwStatusStrip1->TabIndex = 7;
			this->mwStatusStrip1->Text = "mwStatusStrip1";
			// 
			// statusText
			// 
			this->statusText->Name = "statusText";
			this->statusText->Size = System::Drawing::Size(143, 17);
			this->statusText->Spring = true;
			this->statusText->Text = "Ready.";
			// 
			// statusProgress
			// 
			this->statusProgress->Name = "statusProgress";
			this->statusProgress->Size = System::Drawing::Size(100, 16);
			// 
			// tableLayoutPanel1
			// 
			this->tableLayoutPanel1->ColumnCount = 1;
			this->tableLayoutPanel1->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent, 100.0F));
			this->tableLayoutPanel1->Controls->Add(this->dialogButtons1, 0, 2);
			this->tableLayoutPanel1->Controls->Add(this->grdSlider, 0, 1);
			this->tableLayoutPanel1->Controls->Add(this->grpPreview, 0, 0);
			this->tableLayoutPanel1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->tableLayoutPanel1->Location = System::Drawing::Point(0, 0);
			this->tableLayoutPanel1->Name = "tableLayoutPanel1";
			this->tableLayoutPanel1->RowCount = 3;
			this->tableLayoutPanel1->RowStyles->Add(gcnew System::Windows::Forms::RowStyle());
			this->tableLayoutPanel1->RowStyles->Add(gcnew System::Windows::Forms::RowStyle());
			this->tableLayoutPanel1->RowStyles->Add(gcnew System::Windows::Forms::RowStyle());
			this->tableLayoutPanel1->Size = System::Drawing::Size(260, 232);
			this->tableLayoutPanel1->TabIndex = 10;
			// 
			// ColorPicker
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(260, 254);
			this->Controls->Add(this->tableLayoutPanel1);
			this->Controls->Add(this->mwStatusStrip1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->Icon = (safe_cast<System::Drawing::Icon^>(resources->GetObject("$this.Icon")));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "ColorPicker";
			this->ShowInTaskbar = false;
			this->Text = "Choose Colors";
			this->grpPreview->ResumeLayout(false);
			this->mwStatusStrip1->ResumeLayout(false);
			this->mwStatusStrip1->PerformLayout();
			this->tableLayoutPanel1->ResumeLayout(false);
			this->tableLayoutPanel1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		Color ColorPicker::LowColor::get()
		{
			return grdSlider->MinimumColor;
		}

		void ColorPicker::LowColor::set(Color value)
		{
			grdSlider->MinimumColor = value;
			if (Visible)
			{
				lblPreview->Invalidate();
			}
		}

		Color ColorPicker::HighColor::get()
		{
			return grdSlider->MaximumColor;
		}

		void ColorPicker::HighColor::set(Color value)
		{
			grdSlider->MaximumColor = value;
			if (Visible)
			{
				lblPreview->Invalidate();
			}
		}

		IProgressHandler ^ColorPicker::ProgressHandler::get()
		{
			return mwStatusStrip1;
		}

		void ColorPicker::BtnCancelClick(Object ^sender, EventArgs ^e)
		{
			DialogResult = System::Windows::Forms::DialogResult::Cancel;
			Close();
		}

		void ColorPicker::BtnOkClick(Object ^sender, EventArgs ^e)
		{
			DialogResult = System::Windows::Forms::DialogResult::OK;
			if (_rasterCategory != nullptr)
			{
				_rasterCategory->LowColor = grdSlider->MinimumColor;
				_rasterCategory->HighColor = grdSlider->MaximumColor;
			}
			Close();
		}

		void ColorPicker::LblPreviewPaint(Object ^sender, PaintEventArgs ^e)
		{

			UpdatePreview(e);
		}

		void ColorPicker::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void ColorPicker::UpdatePreview(PaintEventArgs ^e)
		{
			Graphics ^g = e->Graphics;
			if (grdSlider == nullptr || lblPreview == nullptr)
			{
				return;
			}
			System::Drawing::Drawing2D::LinearGradientBrush ^br = gcnew System::Drawing::Drawing2D::LinearGradientBrush(lblPreview->ClientRectangle, grdSlider->MinimumColor, grdSlider->MaximumColor, System::Drawing::Drawing2D::LinearGradientMode::Horizontal);
			g->FillRectangle(br, e->ClipRectangle);
			delete br;

		}

		void ColorPicker::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			OnChangesApplied();
		}

		void ColorPicker::OnChangesApplied()
		{
			ChangesApplied(this, gcnew EventArgs());
		}
	}
}
