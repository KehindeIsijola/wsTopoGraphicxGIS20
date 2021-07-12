#include "OpenDataDialog.h"

using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{

		void OpenDataDialog::InitializeComponent()
		{
			this->SuspendLayout();
			this->directoryView1 = new MapWindow::Components->DirectoryView();
			// 
			// directoryView1
			// 
			this->directoryView1->ControlRectangle = new System::Drawing::Rectangle(0, 0, 600, 495);
			this->directoryView1->Directory = nullptr;
			this->directoryView1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->directoryView1->DocumentRectangle = new System::Drawing::Rectangle(0, 0, 600, 1);
			this->directoryView1->HorizontalScrollEnabled = true;
			this->directoryView1->IsInitialized = false;
			this->directoryView1->Location = new System::Drawing::Point(0, 0);
			this->directoryView1->Name = L"directoryView1";
			this->directoryView1->ResetOnResize = false;
			this->directoryView1->SelectedItem = nullptr;
			this->directoryView1->Size = new System::Drawing::Size(600, 495);
			this->directoryView1->TabIndex = 0;
			this->directoryView1->Text = L"directoryView1";
			this->directoryView1->VerticalScrollEnabled = true;
			// 
			// OpenDataDialog
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(600, 495);
			this->Controls->Add(this->directoryView1);
			this->Name = L"OpenDataDialog";
			this->Text = L"frmOpenDataDialog";
			this->ResumeLayout(false);

		}

		OpenDataDialog::OpenDataDialog()
		{
			InitializeComponent();
		}

		void OpenDataDialog::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}
	}
}
