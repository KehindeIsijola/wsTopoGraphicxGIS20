#include "DetailedLineSymbolDialog.h"

using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		void DetailedLineSymbolDialog::InitializeComponent()
		{
			this->panel1 = new System::Windows::Forms::Panel();
			this->dialogButtons1 = new MapWindow::Components->DialogButtons();
			this->detailedLineSymbolControl = new MapWindow::Forms::DetailedLineSymbolControl();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->dialogButtons1);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = new System::Drawing::Point(0, 437);
			this->panel1->Name = L"panel1";
			this->panel1->Size = new System::Drawing::Size(624, 29);
			this->panel1->TabIndex = 1;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->dialogButtons1->Location = new System::Drawing::Point(0, 4);
			this->dialogButtons1->Name = L"dialogButtons1";
			this->dialogButtons1->Size = new System::Drawing::Size(624, 25);
			this->dialogButtons1->TabIndex = 0;
			// 
			// detailedLineSymbolControl
			// 
			this->detailedLineSymbolControl->Dock = System::Windows::Forms::DockStyle::Fill;
			this->detailedLineSymbolControl->Location = new System::Drawing::Point(0, 0);
			this->detailedLineSymbolControl->Name = L"detailedLineSymbolControl";
			this->detailedLineSymbolControl->Size = new System::Drawing::Size(624, 437);
			this->detailedLineSymbolControl->TabIndex = 0;
			// 
			// DetailedLineSymbolDialog
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(624, 466);
			this->Controls->Add(this->detailedLineSymbolControl);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"DetailedLineSymbolDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Line Symbol";
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		DetailedLineSymbolDialog::DetailedLineSymbolDialog()
		{
			InitializeComponent();
			Configure();
		}

		DetailedLineSymbolDialog::DetailedLineSymbolDialog(ILineSymbolizer *original)
		{
			InitializeComponent();
			detailedLineSymbolControl->Initialize(original);
			Configure();
		}

		void DetailedLineSymbolDialog::Configure()
		{
			dialogButtons1->OkClicked += btnOk_Click;
			dialogButtons1->CancelClicked += btnCancel_Click;
			dialogButtons1->ApplyClicked += btnApply_Click;
		}

		ILineSymbolizer *DetailedLineSymbolDialog::getSymbolizer() const
		{
			if (detailedLineSymbolControl == nullptr)
			{
				return nullptr;
			}
			return detailedLineSymbolControl->Symbolizer;
		}

		void DetailedLineSymbolDialog::setSymbolizer(ILineSymbolizer *value)
		{
			if (detailedLineSymbolControl == nullptr)
			{
				return;
			}
			detailedLineSymbolControl->Symbolizer = value;
		}

		void DetailedLineSymbolDialog::btnApply_Click(std::any sender, EventArgs *e)
		{
			OnApplyChanges();
		}

		void DetailedLineSymbolDialog::btnCancel_Click(std::any sender, EventArgs *e)
		{
			Close();
		}

		void DetailedLineSymbolDialog::btnOk_Click(std::any sender, EventArgs *e)
		{
			OnApplyChanges();
			Close();
		}

		void DetailedLineSymbolDialog::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void DetailedLineSymbolDialog::OnApplyChanges()
		{
			detailedLineSymbolControl->ApplyChanges();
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
