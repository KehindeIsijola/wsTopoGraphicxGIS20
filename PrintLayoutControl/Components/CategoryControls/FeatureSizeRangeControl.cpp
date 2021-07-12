#include "FeatureSizeRangeControl.h"
#include "SizeRangeEventArgs.h"
#include "PointSymbolView.h"
#include "LineSymbolView.h"
#include "FeatureSizeRange.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		FeatureSizeRangeControl::FeatureSizeRangeControl()
		{
			InitializeComponent();
			_pointDialog = gcnew DetailedPointSymbolDialog();
			_pointDialog->ChangesApplied += gcnew System::EventHandler(this, &FeatureSizeRangeControl::_pointDialog_ChangesApplied);
			_lineDialog = gcnew DetailedLineSymbolDialog();
			_lineDialog->ChangesApplied += gcnew EventHandler(this, &FeatureSizeRangeControl::_lineDialog_ChangesApplied);
		}

		void FeatureSizeRangeControl::_lineDialog_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			if (_sizeRange == nullptr)
			{
				return;
			}
			_sizeRange->Symbolizer = _lineDialog->Symbolizer;
			UpdateControls();
		}

		void FeatureSizeRangeControl::_pointDialog_ChangesApplied(Object ^sender, System::EventArgs ^e)
		{
			if (_sizeRange == nullptr)
			{
				return;
			}
			_sizeRange->Symbolizer = _pointDialog->Symbolizer;
			UpdateControls();
		}

		IFeatureScheme ^FeatureSizeRangeControl::Scheme::get()
		{
			return _scheme;
		}

		void FeatureSizeRangeControl::Scheme::set(IFeatureScheme ^value)
		{
			_scheme = value;
			IPointScheme ^ps = dynamic_cast<IPointScheme^>(_scheme);
			if (ps != nullptr)
			{
				if (ps->Categories->Count > 0)
				{
					_sizeRange->Symbolizer = ps->Categories[0].Symbolizer;
				}
			}
			ILineScheme ^ls = dynamic_cast<ILineScheme^>(_scheme);
			if (ls != nullptr)
			{
				if (ls->Categories->Count > 0)
				{
					_sizeRange->Symbolizer = ls->Categories[0].Symbolizer;
				}
			}



			UpdateControls();
		}

		void FeatureSizeRangeControl::DisposeObject(bool disposing)
		{
			if (components != nullptr && disposing)
			{
				for each (Control ^control in components->Components)
				{
					delete control;
				}
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void FeatureSizeRangeControl::InitializeComponent()
		{
			this->nudStart = gcnew System::Windows::Forms::NumericUpDown();
			this->nudEnd = gcnew System::Windows::Forms::NumericUpDown();
			this->label1 = gcnew System::Windows::Forms::Label();
			this->grpSizeRange = gcnew System::Windows::Forms::GroupBox();
			this->psvStart = gcnew TopoGraphicxGIS::Components::PointSymbolView();
			this->psvEnd = gcnew TopoGraphicxGIS::Components::PointSymbolView();
			this->lsvStart = gcnew TopoGraphicxGIS::Components::LineSymbolView();
			this->lsvEnd = gcnew TopoGraphicxGIS::Components::LineSymbolView();
			this->trkEnd = gcnew System::Windows::Forms::TrackBar();
			this->btnEdit = gcnew System::Windows::Forms::Button();
			this->trkStart = gcnew System::Windows::Forms::TrackBar();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->chkSizeRange = gcnew System::Windows::Forms::CheckBox();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudStart))->BeginInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudEnd))->BeginInit();
			this->grpSizeRange->SuspendLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->trkEnd))->BeginInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->trkStart))->BeginInit();
			this->SuspendLayout();
			// 
			// nudStart
			// 
			this->nudStart->Location = gcnew System::Drawing::Point(172, 94);
			this->nudStart->Maximum = System::Decimal(gcnew array<int>(4) {128, 0, 0, 0});
			this->nudStart->Minimum = System::Decimal(gcnew array<int>(4) {1, 0, 0, 0});
			this->nudStart->Name = "nudStart";
			this->nudStart->Size = gcnew System::Drawing::Size(41, 20);
			this->nudStart->TabIndex = 0;
			this->nudStart->Value = System::Decimal(gcnew array<int>(4) {5, 0, 0, 0});
			this->nudStart->ValueChanged += gcnew System::EventHandler(this, &FeatureSizeRangeControl::nudStart_ValueChanged);
			// 
			// nudEnd
			// 
			this->nudEnd->Location = gcnew System::Drawing::Point(9, 189);
			this->nudEnd->Maximum = System::Decimal(gcnew array<int>(4) {128, 0, 0, 0});
			this->nudEnd->Minimum = System::Decimal(gcnew array<int>(4) {1, 0, 0, 0});
			this->nudEnd->Name = "nudEnd";
			this->nudEnd->Size = gcnew System::Drawing::Size(45, 20);
			this->nudEnd->TabIndex = 1;
			this->nudEnd->Value = System::Decimal(gcnew array<int>(4) {20, 0, 0, 0});
			this->nudEnd->ValueChanged += gcnew System::EventHandler(this, &FeatureSizeRangeControl::nudEnd_ValueChanged);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = gcnew System::Drawing::Point(169, 78);
			this->label1->Name = "label1";
			this->label1->Size = gcnew System::Drawing::Size(33, 13);
			this->label1->TabIndex = 2;
			this->label1->Text = "From:";
			// 
			// grpSizeRange
			// 
			this->grpSizeRange->Controls->Add(this->lsvStart);
			this->grpSizeRange->Controls->Add(this->lsvEnd);
			this->grpSizeRange->Controls->Add(this->trkEnd);
			this->grpSizeRange->Controls->Add(this->btnEdit);
			this->grpSizeRange->Controls->Add(this->trkStart);
			this->grpSizeRange->Controls->Add(this->label2);
			this->grpSizeRange->Controls->Add(this->chkSizeRange);
			this->grpSizeRange->Controls->Add(this->nudStart);
			this->grpSizeRange->Controls->Add(this->nudEnd);
			this->grpSizeRange->Controls->Add(this->label1);
			this->grpSizeRange->Controls->Add(this->psvStart);
			this->grpSizeRange->Controls->Add(this->psvEnd);
			this->grpSizeRange->Dock = System::Windows::Forms::DockStyle::Fill;
			this->grpSizeRange->Location = gcnew System::Drawing::Point(0, 0);
			this->grpSizeRange->Name = "grpSizeRange";
			this->grpSizeRange->Size = gcnew System::Drawing::Size(223, 229);
			this->grpSizeRange->TabIndex = 3;
			this->grpSizeRange->TabStop = false;
			// 
			// psvStart
			// 
			this->psvStart->BackColor = System::Drawing::Color::White;
			this->psvStart->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->psvStart->Location = gcnew System::Drawing::Point(60, 19);
			this->psvStart->Name = "psvStart";
			this->psvStart->Size = gcnew System::Drawing::Size(100, 100);
			this->psvStart->TabIndex = 0;
			this->psvStart->Text = "pointSymbolView1";
			// 
			// psvEnd
			// 
			this->psvEnd->BackColor = System::Drawing::Color::White;
			this->psvEnd->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->psvEnd->Location = gcnew System::Drawing::Point(60, 123);
			this->psvEnd->Name = "psvEnd";
			this->psvEnd->Size = gcnew System::Drawing::Size(100, 100);
			this->psvEnd->TabIndex = 1;
			this->psvEnd->Text = "pointSymbolView2";
			// 
			// lsvStart
			// 
			this->lsvStart->BackColor = System::Drawing::Color::White;
			this->lsvStart->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lsvStart->Location = gcnew System::Drawing::Point(60, 19);
			this->lsvStart->Name = "lsvStart";
			this->lsvStart->Size = gcnew System::Drawing::Size(100, 100);
			this->lsvStart->TabIndex = 0;
			this->lsvStart->Text = "lineSymbolView1";
			// 
			// lsvEnd
			// 
			this->lsvEnd->BackColor = System::Drawing::Color::White;
			this->lsvEnd->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lsvEnd->Location = gcnew System::Drawing::Point(60, 123);
			this->lsvEnd->Name = "lsvEnd";
			this->lsvEnd->Size = gcnew System::Drawing::Size(100, 100);
			this->lsvEnd->TabIndex = 1;
			this->lsvEnd->Text = "lineSymbolView2";
			// 
			// trkEnd
			// 
			this->trkEnd->Location = gcnew System::Drawing::Point(166, 123);
			this->trkEnd->Maximum = 128;
			this->trkEnd->Minimum = 1;
			this->trkEnd->Name = "trkEnd";
			this->trkEnd->Orientation = System::Windows::Forms::Orientation::Vertical;
			this->trkEnd->RightToLeft = System::Windows::Forms::RightToLeft::Yes;
			this->trkEnd->RightToLeftLayout = true;
			this->trkEnd->Size = gcnew System::Drawing::Size(45, 100);
			this->trkEnd->TabIndex = 9;
			this->trkEnd->TickFrequency = 16;
			this->trkEnd->Value = 20;
			this->trkEnd->Scroll += gcnew System::EventHandler(this, &FeatureSizeRangeControl::trkEnd_Scroll);
			// 
			// btnEdit
			// 
			this->btnEdit->Location = gcnew System::Drawing::Point(172, 19);
			this->btnEdit->Name = "btnEdit";
			this->btnEdit->Size = gcnew System::Drawing::Size(39, 22);
			this->btnEdit->TabIndex = 7;
			this->btnEdit->Text = "Edit";
			this->btnEdit->UseVisualStyleBackColor = true;
			this->btnEdit->Click += gcnew System::EventHandler(this, &FeatureSizeRangeControl::btnEdit_Click);
			// 
			// trkStart
			// 
			this->trkStart->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left)));
			this->trkStart->Location = gcnew System::Drawing::Point(9, 19);
			this->trkStart->Maximum = 128;
			this->trkStart->Minimum = 1;
			this->trkStart->Name = "trkStart";
			this->trkStart->Orientation = System::Windows::Forms::Orientation::Vertical;
			this->trkStart->RightToLeft = System::Windows::Forms::RightToLeft::No;
			this->trkStart->Size = gcnew System::Drawing::Size(45, 100);
			this->trkStart->TabIndex = 8;
			this->trkStart->TickFrequency = 16;
			this->trkStart->Value = 5;
			this->trkStart->Scroll += gcnew System::EventHandler(this, &FeatureSizeRangeControl::trkStart_Scroll);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = gcnew System::Drawing::Point(6, 173);
			this->label2->Name = "label2";
			this->label2->Size = gcnew System::Drawing::Size(23, 13);
			this->label2->TabIndex = 4;
			this->label2->Text = "To:";
			// 
			// chkSizeRange
			// 
			this->chkSizeRange->AutoSize = true;
			this->chkSizeRange->Location = gcnew System::Drawing::Point(9, 0);
			this->chkSizeRange->Name = "chkSizeRange";
			this->chkSizeRange->Size = gcnew System::Drawing::Size(81, 17);
			this->chkSizeRange->TabIndex = 3;
			this->chkSizeRange->Text = "Size Range";
			this->chkSizeRange->UseVisualStyleBackColor = true;
			this->chkSizeRange->CheckedChanged += gcnew System::EventHandler(this, &FeatureSizeRangeControl::chkSizeRange_CheckedChanged);
			// 
			// FeatureSizeRangeControl
			// 
			this->Controls->Add(this->grpSizeRange);
			this->Name = "FeatureSizeRangeControl";
			this->Size = gcnew System::Drawing::Size(223, 229);
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudStart))->EndInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudEnd))->EndInit();
			this->grpSizeRange->ResumeLayout(false);
			this->grpSizeRange->PerformLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->trkEnd))->EndInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->trkStart))->EndInit();
			this->ResumeLayout(false);

		}

		void FeatureSizeRangeControl::Initialize(SizeRangeEventArgs ^args)
		{
			if (_sizeRange == nullptr)
			{
				return;
			}
			_sizeRange->Start = args->StartSize;
			_sizeRange->End = args->EndSize;
			_sizeRange->Symbolizer = args->Template;
			_sizeRange->UseSizeRange = args->UseSizeRange;
			IPointSymbolizer ^ps = dynamic_cast<IPointSymbolizer^>(args->Template);
			if (ps != nullptr)
			{
				psvStart->Visible = true;
				psvEnd->Visible = true;
				lsvStart->Visible = false;
				lsvEnd->Visible = false;
			}
			ILineSymbolizer ^ls = dynamic_cast<ILineSymbolizer^>(args->Template);
			if (ls != nullptr)
			{
				lsvStart->Visible = true;
				lsvEnd->Visible = true;
				psvStart->Visible = false;
				psvEnd->Visible = false;
			}
		}

		FeatureSizeRange ^FeatureSizeRangeControl::SizeRange::get()
		{
			return _sizeRange;
		}

		void FeatureSizeRangeControl::SizeRange::set(FeatureSizeRange ^value)
		{
			_sizeRange = value;
			UpdateControls();
		}

		void FeatureSizeRangeControl::nudStart_ValueChanged(Object ^sender, System::EventArgs ^e)
		{

			if (_sizeRange == nullptr)
			{
				return;
			}
			_sizeRange->Start = safe_cast<int>(nudStart->Value);
			UpdateControls();
		}

		void FeatureSizeRangeControl::UpdateControls()
		{
			if (_ignore)
			{
				return;
			}
			_ignore = true;

			if (_sizeRange == nullptr)
			{
				_ignore = false;
				return;
			}
			chkSizeRange->Checked = _sizeRange->UseSizeRange;
			trkStart->Value = safe_cast<int>(_sizeRange->Start);
			trkEnd->Value = safe_cast<int>(_sizeRange->End);
			IPointSymbolizer ^ps = dynamic_cast<IPointSymbolizer^>(_sizeRange->Symbolizer);
			if (ps != nullptr)
			{
				Color ^color = ps->GetFillColor();
				if (_scheme != nullptr && _scheme->EditorSettings.UseColorRange)
				{
					color = _scheme->EditorSettings.StartColor;
				}
				if (chkSizeRange->Checked)
				{
					psvStart->Symbolizer = dynamic_cast<IPointSymbolizer^>(_sizeRange->GetSymbolizer(_sizeRange->Start, color));
				}
				else
				{
					IPointSymbolizer ^sm = ps->Copy();
					sm->SetFillColor(color);
					psvStart->Symbolizer = sm;
				}
				if (_scheme != nullptr && _scheme->EditorSettings.UseColorRange)
				{
					color = _scheme->EditorSettings.EndColor;
				}
				if (chkSizeRange->Checked)
				{
					psvEnd->Symbolizer = dynamic_cast<IPointSymbolizer^>(_sizeRange->GetSymbolizer(_sizeRange->End, color));
				}
				else
				{
					IPointSymbolizer ^sm = ps->Copy();
					sm->SetFillColor(color);
					psvEnd->Symbolizer = sm;
				}
			}

			ILineSymbolizer ^ls = dynamic_cast<ILineSymbolizer^>(_sizeRange->Symbolizer);
			if (ls != nullptr)
			{
				Color ^color = ls->GetFillColor();
				if (_scheme != nullptr && _scheme->EditorSettings.UseColorRange)
				{
					color = _scheme->EditorSettings.StartColor;
				}
				if (chkSizeRange->Checked)
				{
					lsvStart->Symbolizer = dynamic_cast<ILineSymbolizer^>(_sizeRange->GetSymbolizer(_sizeRange->Start, color));
				}
				else
				{
					ILineSymbolizer ^sm = ls->Copy();
					sm->SetFillColor(color);
					lsvStart->Symbolizer = sm;
				}
				if (_scheme != nullptr && _scheme->EditorSettings.UseColorRange)
				{
					color = _scheme->EditorSettings.EndColor;
				}
				if (chkSizeRange->Checked)
				{
					lsvEnd->Symbolizer = dynamic_cast<ILineSymbolizer^>(_sizeRange->GetSymbolizer(_sizeRange->End, color));
				}
				else
				{
					ILineSymbolizer ^sm = ls->Copy();
					sm->SetFillColor(color);
					lsvEnd->Symbolizer = sm;
				}
			}


			nudStart->Value = safe_cast<Decimal>(_sizeRange->Start);
			nudEnd->Value = safe_cast<Decimal>(_sizeRange->End);

			_ignore = false;

			OnSizeRangeChanged();
		}

		void FeatureSizeRangeControl::nudEnd_ValueChanged(Object ^sender, System::EventArgs ^e)
		{
			if (_sizeRange == nullptr)
			{
				return;
			}
			_sizeRange->End = safe_cast<int>(nudEnd->Value);
			UpdateControls();
		}

		void FeatureSizeRangeControl::trkEnd_Scroll(Object ^sender, System::EventArgs ^e)
		{
			if (_sizeRange == nullptr)
			{
				return;
			}
			_sizeRange->End = trkEnd->Value;
			UpdateControls();
		}

		void FeatureSizeRangeControl::trkStart_Scroll(Object ^sender, System::EventArgs ^e)
		{
			if (_sizeRange == nullptr)
			{
				return;
			}
			_sizeRange->Start = trkStart->Value;
			UpdateControls();
		}

		void FeatureSizeRangeControl::chkSizeRange_CheckedChanged(Object ^sender, System::EventArgs ^e)
		{
			if (_sizeRange == nullptr)
			{
				return;
			}
			_sizeRange->UseSizeRange = chkSizeRange->Checked;
			UpdateControls();
		}

		void FeatureSizeRangeControl::btnEdit_Click(Object ^sender, System::EventArgs ^e)
		{
			if (_sizeRange == nullptr)
			{
				return;
			}
			IPointSymbolizer ^ps = dynamic_cast<IPointSymbolizer^>(_sizeRange->Symbolizer);
			if (ps != nullptr)
			{
				_pointDialog->Symbolizer = dynamic_cast<IPointSymbolizer^>(_sizeRange->Symbolizer);
				_pointDialog->ShowDialog(this);
			}
			ILineSymbolizer ^ls = dynamic_cast<ILineSymbolizer^>(_sizeRange->Symbolizer);
			if (ls != nullptr)
			{
				_lineDialog->Symbolizer = dynamic_cast<ILineSymbolizer^>(_sizeRange->Symbolizer);
				_lineDialog->ShowDialog(this);
			}
		}

		void FeatureSizeRangeControl::OnSizeRangeChanged()
		{
			SizeRangeChanged(this, gcnew SizeRangeEventArgs(_sizeRange));
		}
	}
}
