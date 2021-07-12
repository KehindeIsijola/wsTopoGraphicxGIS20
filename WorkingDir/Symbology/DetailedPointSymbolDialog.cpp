#include "DetailedPointSymbolDialog.h"

using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		void DetailedPointSymbolDialog::InitializeComponent()
		{
			this->panel1 = new System::Windows::Forms::Panel();
			this->detailedPointSymbolControl1 = new MapWindow::Forms::DetailedPointSymbolControl();
			this->dialogButtons1 = new MapWindow::Components->DialogButtons();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->dialogButtons1);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = new System::Drawing::Point(0, 447);
			this->panel1->Name = L"panel1";
			this->panel1->Size = new System::Drawing::Size(614, 27);
			this->panel1->TabIndex = 0;
			// 
			// detailedPointSymbolControl1
			// 
			this->detailedPointSymbolControl1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->detailedPointSymbolControl1->Location = new System::Drawing::Point(0, 0);
			this->detailedPointSymbolControl1->Name = L"detailedPointSymbolControl1";
			this->detailedPointSymbolControl1->Size = new System::Drawing::Size(614, 447);
			this->detailedPointSymbolControl1->Symbolizer = nullptr;
			this->detailedPointSymbolControl1->TabIndex = 1;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->dialogButtons1->Location = new System::Drawing::Point(0, 2);
			this->dialogButtons1->Name = L"dialogButtons1";
			this->dialogButtons1->Size = new System::Drawing::Size(614, 25);
			this->dialogButtons1->TabIndex = 0;
			// 
			// DetailedPointSymbolDialog
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(614, 474);
			this->Controls->Add(this->detailedPointSymbolControl1);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"DetailedPointSymbolDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Point Symbolizer Dialog";
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		DetailedPointSymbolDialog::DetailedPointSymbolDialog()
		{
			InitializeComponent();
			Configure();
		}

		DetailedPointSymbolDialog::DetailedPointSymbolDialog(IPointSymbolizer *original)
		{
			InitializeComponent();
			detailedPointSymbolControl1->Initialize(original);
			Configure();
		}

		void DetailedPointSymbolDialog::Configure()
		{
			dialogButtons1->OkClicked += btnOk_Click;
			dialogButtons1->CancelClicked += btnCancel_Click;
			dialogButtons1->ApplyClicked += btnApply_Click;
		}

		IPointSymbolizer *DetailedPointSymbolDialog::getSymbolizer() const
		{
			if (detailedPointSymbolControl1 == nullptr)
			{
				return nullptr;
			}
			return detailedPointSymbolControl1->Symbolizer;
		}

		void DetailedPointSymbolDialog::setSymbolizer(IPointSymbolizer *value)
		{
			if (detailedPointSymbolControl1 == nullptr)
			{
				return;
			}
			detailedPointSymbolControl1->Symbolizer = value;
		}

		void DetailedPointSymbolDialog::btnApply_Click(std::any sender, EventArgs *e)
		{
			OnApplyChanges();
		}

		void DetailedPointSymbolDialog::btnCancel_Click(std::any sender, EventArgs *e)
		{
			Close();
		}

		void DetailedPointSymbolDialog::btnOk_Click(std::any sender, EventArgs *e)
		{
			OnApplyChanges();
			Close();
		}

		void DetailedPointSymbolDialog::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void DetailedPointSymbolDialog::OnApplyChanges()
		{
			detailedPointSymbolControl1->ApplyChanges();
			if (ChangesApplied != nullptr)
			{
				for (auto listener : ChangesApplied->listeners())
				{
					listener(this, new EventArgs());
				}
			}
		}
	}
}
