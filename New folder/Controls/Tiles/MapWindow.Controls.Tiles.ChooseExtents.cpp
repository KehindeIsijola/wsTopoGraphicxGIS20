#include "MapWindow.Controls.Tiles.ChooseExtents.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{

			ChooseExtents::ChooseExtents(Extents *ext)
			{
				InitializeComponent();
				if (ext != nullptr)
				{
					double xMin, xMax, yMin, yMax, zMin, zMax;
					ext->GetBounds(xMin, yMin, zMin, xMax, yMax, zMax);
					txtMinLat->Text = std::to_wstring(yMin);
					txtMaxLat->Text = std::to_wstring(yMax);
					txtMinLng->Text = std::to_wstring(xMin);
					txtMaxLng->Text = std::to_wstring(xMax);
				}
			}

			void ChooseExtents::btnOk_Click(std::any sender, EventArgs *e)
			{
				if (this->CheckData())
				{
					this->DialogResult = System::Windows::Forms::DialogResult::OK;
				}
			}

			bool ChooseExtents::CheckData()
			{
				try
				{
					double yMin = std::stod(txtMinLat->Text);
					double yMax = std::stod(txtMaxLat->Text);
					double xMin = std::stod(txtMinLng->Text);
					double xMax = std::stod(txtMaxLng->Text);

					if (xMin <= xMax && yMin <= yMax)
					{
						return true;
					}
					else
					{
						MessageBox::Show(L"Minimum value should be less than maximum");
					}
				}
				catch (const Exception &ex)
				{
					MessageBox::Show(L"Invalid format of number");
				}
				return false;
			}

			Extents *ChooseExtents::GetExtents()
			{
				try
				{
					double yMin = std::stod(txtMinLat->Text);
					double yMax = std::stod(txtMaxLat->Text);
					double xMin = std::stod(txtMinLng->Text);
					double xMax = std::stod(txtMaxLng->Text);
					Extents *ext = new Extents();
					ext->SetBounds(xMin, yMin, 0.0, xMax, yMax, 0.0);
					return ext;
				}
				catch (const Exception &ex)
				{
				}
				return nullptr;
			}

			void ChooseExtents::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void ChooseExtents::InitializeComponent()
			{
				this->txtMinLat = new System::Windows::Forms::TextBox();
				this->txtMaxLat = new System::Windows::Forms::TextBox();
				this->label1 = new System::Windows::Forms::Label();
				this->label2 = new System::Windows::Forms::Label();
				this->txtMaxLng = new System::Windows::Forms::TextBox();
				this->txtMinLng = new System::Windows::Forms::TextBox();
				this->label3 = new System::Windows::Forms::Label();
				this->label4 = new System::Windows::Forms::Label();
				this->label5 = new System::Windows::Forms::Label();
				this->label6 = new System::Windows::Forms::Label();
				this->btnOk = new System::Windows::Forms::Button();
				this->groupBox1 = new System::Windows::Forms::GroupBox();
				this->btnCancel = new System::Windows::Forms::Button();
				this->groupBox1->SuspendLayout();
				this->SuspendLayout();
				// 
				// txtMinLat
				// 
				this->txtMinLat->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->txtMinLat->Location = System::Drawing::Point(91, 27);
				this->txtMinLat->Name = L"txtMinLat";
				this->txtMinLat->Size = System::Drawing::Size(66, 23);
				this->txtMinLat->TabIndex = 0;
				// 
				// txtMaxLat
				// 
				this->txtMaxLat->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->txtMaxLat->Location = System::Drawing::Point(189, 27);
				this->txtMaxLat->Name = L"txtMaxLat";
				this->txtMaxLat->Size = System::Drawing::Size(68, 23);
				this->txtMaxLat->TabIndex = 1;
				// 
				// label1
				// 
				this->label1->AutoSize = true;
				this->label1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label1->Location = System::Drawing::Point(14, 30);
				this->label1->Name = L"label1";
				this->label1->Size = System::Drawing::Size(59, 17);
				this->label1->TabIndex = 2;
				this->label1->Text = L"Latitude";
				// 
				// label2
				// 
				this->label2->AutoSize = true;
				this->label2->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label2->Location = System::Drawing::Point(14, 73);
				this->label2->Name = L"label2";
				this->label2->Size = System::Drawing::Size(71, 17);
				this->label2->TabIndex = 5;
				this->label2->Text = L"Longitude";
				// 
				// txtMaxLng
				// 
				this->txtMaxLng->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->txtMaxLng->Location = System::Drawing::Point(189, 70);
				this->txtMaxLng->Name = L"txtMaxLng";
				this->txtMaxLng->Size = System::Drawing::Size(68, 23);
				this->txtMaxLng->TabIndex = 4;
				// 
				// txtMinLng
				// 
				this->txtMinLng->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->txtMinLng->Location = System::Drawing::Point(91, 70);
				this->txtMinLng->Name = L"txtMinLng";
				this->txtMinLng->Size = System::Drawing::Size(66, 23);
				this->txtMinLng->TabIndex = 3;
				// 
				// label3
				// 
				this->label3->AutoSize = true;
				this->label3->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label3->Location = System::Drawing::Point(163, 30);
				this->label3->Name = L"label3";
				this->label3->Size = System::Drawing::Size(20, 17);
				this->label3->TabIndex = 6;
				this->label3->Text = L"to";
				// 
				// label4
				// 
				this->label4->AutoSize = true;
				this->label4->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label4->Location = System::Drawing::Point(163, 73);
				this->label4->Name = L"label4";
				this->label4->Size = System::Drawing::Size(20, 17);
				this->label4->TabIndex = 7;
				this->label4->Text = L"to";
				// 
				// label5
				// 
				this->label5->AutoSize = true;
				this->label5->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label5->Location = System::Drawing::Point(263, 30);
				this->label5->Name = L"label5";
				this->label5->Size = System::Drawing::Size(60, 17);
				this->label5->TabIndex = 8;
				this->label5->Text = L"degrees";
				// 
				// label6
				// 
				this->label6->AutoSize = true;
				this->label6->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label6->Location = System::Drawing::Point(263, 73);
				this->label6->Name = L"label6";
				this->label6->Size = System::Drawing::Size(60, 17);
				this->label6->TabIndex = 9;
				this->label6->Text = L"degrees";
				// 
				// btnOk
				// 
				this->btnOk->Location = System::Drawing::Point(184, 131);
				this->btnOk->Name = L"btnOk";
				this->btnOk->Size = System::Drawing::Size(82, 27);
				this->btnOk->TabIndex = 10;
				this->btnOk->Text = L"Ok";
				this->btnOk->UseVisualStyleBackColor = true;
				this->btnOk->Click += new System::EventHandler(this->btnOk_Click);
				// 
				// groupBox1
				// 
				this->groupBox1->Controls->Add(this->label1);
				this->groupBox1->Controls->Add(this->txtMinLat);
				this->groupBox1->Controls->Add(this->label6);
				this->groupBox1->Controls->Add(this->txtMaxLat);
				this->groupBox1->Controls->Add(this->label5);
				this->groupBox1->Controls->Add(this->txtMinLng);
				this->groupBox1->Controls->Add(this->label4);
				this->groupBox1->Controls->Add(this->txtMaxLng);
				this->groupBox1->Controls->Add(this->label3);
				this->groupBox1->Controls->Add(this->label2);
				this->groupBox1->Location = System::Drawing::Point(12, 12);
				this->groupBox1->Name = L"groupBox1";
				this->groupBox1->Size = System::Drawing::Size(342, 113);
				this->groupBox1->TabIndex = 11;
				this->groupBox1->TabStop = false;
				this->groupBox1->Text = L"Extents";
				// 
				// btnCancel
				// 
				this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnCancel->Location = System::Drawing::Point(272, 131);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = System::Drawing::Size(82, 27);
				this->btnCancel->TabIndex = 12;
				this->btnCancel->Text = L"Cancel";
				this->btnCancel->UseVisualStyleBackColor = true;
				// 
				// ChooseExtents
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->btnCancel;
				this->ClientSize = System::Drawing::Size(362, 164);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->groupBox1);
				this->Controls->Add(this->btnOk);
				this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
				this->MaximizeBox = false;
				this->MinimizeBox = false;
				this->Name = L"ChooseExtents";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Type in the extents";
				this->groupBox1->ResumeLayout(false);
				this->groupBox1->PerformLayout();
				this->ResumeLayout(false);

			}
		}
	}
}
