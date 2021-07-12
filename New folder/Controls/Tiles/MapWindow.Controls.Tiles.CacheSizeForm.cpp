#include "MapWindow.Controls.Tiles.CacheSizeForm.h"
#include "MapWindow.Controls.Tiles.CacheSizeControl.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{

			CacheSizeForm::CacheSizeForm(MapWinGIS::Tiles *tiles)
			{
				InitializeComponent();
				//this.cacheSizeControl1.Init(tiles, MapWinGIS.tkCacheType.RAM);
			}

			void CacheSizeForm::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void CacheSizeForm::InitializeComponent()
			{
				this->button1 = new System::Windows::Forms::Button();
				this->cacheSizeControl1 = new MapWindow::Controls::Tiles::CacheSizeControl();
				this->SuspendLayout();
				// 
				// button1
				// 
				this->button1->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->button1->Location = System::Drawing::Point(255, 106);
				this->button1->Name = L"button1";
				this->button1->Size = System::Drawing::Size(86, 25);
				this->button1->TabIndex = 5;
				this->button1->Text = L"Close";
				this->button1->UseVisualStyleBackColor = true;
				// 
				// cacheSizeControl1
				// 
				this->cacheSizeControl1->Location = System::Drawing::Point(12, 12);
				this->cacheSizeControl1->Name = L"cacheSizeControl1";
				this->cacheSizeControl1->Size = System::Drawing::Size(329, 88);
				this->cacheSizeControl1->TabIndex = 6;
				// 
				// CacheSizeForm
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->button1;
				this->ClientSize = System::Drawing::Size(350, 138);
				this->Controls->Add(this->cacheSizeControl1);
				this->Controls->Add(this->button1);
				this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
				this->MaximizeBox = false;
				this->MinimizeBox = false;
				this->Name = L"CacheSizeForm";
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Cache size";
				this->ResumeLayout(false);

			}
		}
	}
}
