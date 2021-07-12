#include "GMap.NET.MapWindow.Tiles.frmCacheExtents.h"

namespace GMap
{
	namespace NET
	{
		namespace MapWindow
		{
			namespace Tiles
			{

				frmCacheExtents::frmCacheExtents()
				{
					InitializeComponent();
				}

				void frmCacheExtents::Dispose(bool disposing)
				{
					if (disposing && (components != nullptr))
					{
						delete components;
					}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//					base.Dispose(disposing);
				}

				void frmCacheExtents::InitializeComponent()
				{
					this->listView1 = new System::Windows::Forms::ListView();
					this->columnHeader5 = new System::Windows::Forms::ColumnHeader();
					this->columnHeader6 = new System::Windows::Forms::ColumnHeader();
					this->button3 = new System::Windows::Forms::Button();
					this->button4 = new System::Windows::Forms::Button();
					this->button5 = new System::Windows::Forms::Button();
					this->button1 = new System::Windows::Forms::Button();
					this->label4 = new System::Windows::Forms::Label();
					this->label3 = new System::Windows::Forms::Label();
					this->numericUpDown2 = new System::Windows::Forms::NumericUpDown();
					this->numericUpDown1 = new System::Windows::Forms::NumericUpDown();
					this->label1 = new System::Windows::Forms::Label();
					this->label2 = new System::Windows::Forms::Label();
					(static_cast<System::ComponentModel::ISupportInitialize*>(this->numericUpDown2))->BeginInit();
					(static_cast<System::ComponentModel::ISupportInitialize*>(this->numericUpDown1))->BeginInit();
					this->SuspendLayout();
					// 
					// listView1
					// 
					this->listView1->CheckBoxes = true;
					this->listView1->Columns->AddRange({this->columnHeader5, this->columnHeader6});
					this->listView1->FullRowSelect = true;
					this->listView1->GridLines = true;
					this->listView1->HeaderStyle = System::Windows::Forms::ColumnHeaderStyle::Nonclickable;
					this->listView1->HideSelection = false;
					this->listView1->Location = System::Drawing::Point(12, 12);
					this->listView1->Name = L"listView1";
					this->listView1->Size = System::Drawing::Size(328, 228);
					this->listView1->TabIndex = 4;
					this->listView1->UseCompatibleStateImageBehavior = false;
					this->listView1->View = System::Windows::Forms::View::Details;
					// 
					// columnHeader5
					// 
					this->columnHeader5->Text = L"Name";
					this->columnHeader5->Width = 150;
					// 
					// columnHeader6
					// 
					this->columnHeader6->Text = L"Bounds";
					this->columnHeader6->Width = 150;
					// 
					// button3
					// 
					this->button3->Location = System::Drawing::Point(349, 12);
					this->button3->Name = L"button3";
					this->button3->Size = System::Drawing::Size(63, 32);
					this->button3->TabIndex = 7;
					this->button3->Text = L"Zoom to";
					this->button3->UseVisualStyleBackColor = true;
					// 
					// button4
					// 
					this->button4->Location = System::Drawing::Point(349, 50);
					this->button4->Name = L"button4";
					this->button4->Size = System::Drawing::Size(63, 32);
					this->button4->TabIndex = 8;
					this->button4->Text = L"Remove";
					this->button4->UseVisualStyleBackColor = true;
					// 
					// button5
					// 
					this->button5->Location = System::Drawing::Point(349, 88);
					this->button5->Name = L"button5";
					this->button5->Size = System::Drawing::Size(63, 32);
					this->button5->TabIndex = 9;
					this->button5->Text = L"Clear All";
					this->button5->UseVisualStyleBackColor = true;
					// 
					// button1
					// 
					this->button1->Location = System::Drawing::Point(349, 305);
					this->button1->Name = L"button1";
					this->button1->Size = System::Drawing::Size(63, 32);
					this->button1->TabIndex = 10;
					this->button1->Text = L"Close";
					this->button1->UseVisualStyleBackColor = true;
					// 
					// label4
					// 
					this->label4->AutoSize = true;
					this->label4->Location = System::Drawing::Point(351, 190);
					this->label4->Name = L"label4";
					this->label4->Size = System::Drawing::Size(51, 13);
					this->label4->TabIndex = 3;
					this->label4->Text = L"To zoom:";
					// 
					// label3
					// 
					this->label3->AutoSize = true;
					this->label3->Location = System::Drawing::Point(351, 142);
					this->label3->Name = L"label3";
					this->label3->Size = System::Drawing::Size(61, 13);
					this->label3->TabIndex = 2;
					this->label3->Text = L"From zoom:";
					// 
					// numericUpDown2
					// 
					this->numericUpDown2->Location = System::Drawing::Point(354, 206);
					this->numericUpDown2->Name = L"numericUpDown2";
					this->numericUpDown2->Size = System::Drawing::Size(48, 20);
					this->numericUpDown2->TabIndex = 1;
					this->numericUpDown2->Value = Decimal({20, 0, 0, 0});
					// 
					// numericUpDown1
					// 
					this->numericUpDown1->Location = System::Drawing::Point(354, 158);
					this->numericUpDown1->Name = L"numericUpDown1";
					this->numericUpDown1->Size = System::Drawing::Size(48, 20);
					this->numericUpDown1->TabIndex = 0;
					// 
					// label1
					// 
					this->label1->Location = System::Drawing::Point(12, 306);
					this->label1->Name = L"label1";
					this->label1->Size = System::Drawing::Size(328, 34);
					this->label1->TabIndex = 11;
					this->label1->Text = std::wstring(L"Tip: to add a new extents click the \"Add new...\" button in the Tiles tab of the L") +
						L"egend panel and drag rectangular selection on the map.";
					// 
					// label2
					// 
					this->label2->Location = System::Drawing::Point(12, 252);
					this->label2->Name = L"label2";
					this->label2->Size = System::Drawing::Size(331, 48);
					this->label2->TabIndex = 12;
					this->label2->Text = std::wstring(L"Tip: the disk-based caching will be performed only within extents specified in th") +
						L"is list. If the list is empty, then all tiles are considered eligible for disk c" +
						L"aching.\r\n\r\n";
					// 
					// frmCacheExtents
					// 
					this->setAutoScaleDimensions(System::Drawing::SizeF(6.0F, 13.0F));
					this->setAutoScaleMode(System::Windows::Forms::AutoScaleMode::Font);
					this->setClientSize(System::Drawing::Size(420, 349));
					this->getControls()->Add(this->label2);
					this->getControls()->Add(this->label1);
					this->getControls()->Add(this->label4);
					this->getControls()->Add(this->numericUpDown1);
					this->getControls()->Add(this->label3);
					this->getControls()->Add(this->numericUpDown2);
					this->getControls()->Add(this->button1);
					this->getControls()->Add(this->button3);
					this->getControls()->Add(this->button4);
					this->getControls()->Add(this->listView1);
					this->getControls()->Add(this->button5);
					this->setFormBorderStyle(System::Windows::Forms::FormBorderStyle::FixedDialog);
					this->setMaximizeBox(false);
					this->setMinimizeBox(false);
					this->setName(L"frmCacheExtents");
					this->setStartPosition(System::Windows::Forms::FormStartPosition::CenterParent);
					this->setText(L"Tiles for disk caching");
					(static_cast<System::ComponentModel::ISupportInitialize*>(this->numericUpDown2))->EndInit();
					(static_cast<System::ComponentModel::ISupportInitialize*>(this->numericUpDown1))->EndInit();
					this->ResumeLayout(false);
					this->PerformLayout();

				}
			}
		}
	}
}
