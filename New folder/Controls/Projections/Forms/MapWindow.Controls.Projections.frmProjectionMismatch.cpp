#include "MapWindow.Controls.Projections.frmProjectionMismatch.h"
#include "../Classes/ProjectionDatabase.h"
#include "../../Properties/Resources.Designer.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			frmProjectionMismatch::frmProjectionMismatch(ProjectionDatabase *database)
			{
				InitializeComponent();

				m_database = database;

				btnLayer->Click += [&] (std::any sender, EventArgs *e)
				{
					frmProjectionCompare *form = new frmProjectionCompare(m_projectProj, m_layerProj, m_database);
					form->ShowDialog(this);
					delete form;
                    
				};
			}

			void frmProjectionMismatch::listBox1_DoubleClick(std::any sender, EventArgs *e)
			{
				if (this->listBox1->SelectedIndex >= 0)
				{
					this->DialogResult = System::Windows::Forms::DialogResult::OK;
				}
			}

			int frmProjectionMismatch::ShowProjectionMismatch(ArrayList *list, int selectedIndex, MapWinGIS::GeoProjection *projectProj, MapWinGIS::GeoProjection *layerProj, bool &useForOthers, bool &dontShow)
			{
				if (projectProj == nullptr || layerProj == nullptr)
				{
					throw ArgumentException("No projections for mismatch dialog specified");
				}

				m_projectProj = projectProj;
				m_layerProj = layerProj;

				this->Text = L"Projection mismatch";
				this->lblMessage->Text = L"Layer projection is different from project one." + L"\r\n" +
									   L"Choose the way how to handle it:";
				return this->ShowProjectionDialog(list, selectedIndex, useForOthers, dontShow);
			}

			int frmProjectionMismatch::ShowProjectionAbsence(ArrayList *list, int selectedIndex, MapWinGIS::GeoProjection *projectProj, bool &useForOthers, bool &dontShow)
			{
				if (projectProj == nullptr)
				{
					throw ArgumentException("No projections for mismatch dialog specified");
				}

				m_projectProj = projectProj;

				this->Text = L"Projection absence";
				this->lblMessage->Text = L"Layer projection isn't specified." + L"\r\n" +
									   L"Choose the way how to handle it:";
				btnLayer->Visible = false;
				return this->ShowProjectionDialog(list, selectedIndex, useForOthers, dontShow);
			}

			int frmProjectionMismatch::ShowProjectionDialog(ArrayList *list, int selectedIndex, bool &useForOthers, bool &neverShowDialog)
			{
				if (list->Count == 0)
				{
					throw ArgumentException("List of options must not be empty");
				}

				this->listBox1->DataSource = list;
				if (selectedIndex > 0 && selectedIndex < this->listBox1->Items->Count)
				{
					this->listBox1->SelectedIndex = selectedIndex;
				}
				else if (this->listBox1->Items->Count > 0)
				{
					this->listBox1->SelectedIndex = 0;
				}

				int index = (this->ShowDialog() == System::Windows::Forms::DialogResult::OK) ? this->listBox1->SelectedIndex : -1;
				neverShowDialog = this->chkShowMismatchWarning->Checked;
				useForOthers = this->chkUseAnswerLater->Checked;

				return index;
			}

			void frmProjectionMismatch::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmProjectionMismatch::InitializeComponent()
			{
				this->components = new System::ComponentModel::Container();
				this->lblMessage = new System::Windows::Forms::Label();
				this->listBox1 = new System::Windows::Forms::ListBox();
				this->btnOk = new System::Windows::Forms::Button();
				this->btnCancel = new System::Windows::Forms::Button();
				this->chkUseAnswerLater = new System::Windows::Forms::CheckBox();
				this->pictureBox1 = new System::Windows::Forms::PictureBox();
				this->chkShowMismatchWarning = new System::Windows::Forms::CheckBox();
				this->btnLayer = new System::Windows::Forms::Button();
				this->toolTip1 = new System::Windows::Forms::ToolTip(this->components);
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->pictureBox1))->BeginInit();
				this->SuspendLayout();
				// 
				// lblMessage
				// 
				this->lblMessage->Location = System::Drawing::Point(49, 15);
				this->lblMessage->Name = L"lblMessage";
				this->lblMessage->Size = System::Drawing::Size(241, 32);
				this->lblMessage->TabIndex = 0;
				this->lblMessage->Text = L"Layer projection is different from project one. Choose the way how to handle it:";
				// 
				// listBox1
				// 
				this->listBox1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->listBox1->FormattingEnabled = true;
				this->listBox1->ItemHeight = 16;
				this->listBox1->Items->AddRange({L"Ignore", L"Reproject in new file", L"Reproject inplace", L"Skip file"});
				this->listBox1->Location = System::Drawing::Point(9, 54);
				this->listBox1->Name = L"listBox1";
				this->listBox1->Size = System::Drawing::Size(350, 84);
				this->listBox1->TabIndex = 1;
				this->listBox1->DoubleClick += new System::EventHandler(this->listBox1_DoubleClick);
				// 
				// btnOk
				// 
				this->btnOk->DialogResult = System::Windows::Forms::DialogResult::OK;
				this->btnOk->Location = System::Drawing::Point(265, 144);
				this->btnOk->Name = L"btnOk";
				this->btnOk->Size = System::Drawing::Size(92, 26);
				this->btnOk->TabIndex = 2;
				this->btnOk->Text = L"Ok";
				this->btnOk->UseVisualStyleBackColor = true;
				// 
				// btnCancel
				// 
				this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnCancel->Location = System::Drawing::Point(265, 176);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = System::Drawing::Size(92, 26);
				this->btnCancel->TabIndex = 3;
				this->btnCancel->Text = L"Cancel";
				this->btnCancel->UseVisualStyleBackColor = true;
				// 
				// chkUseAnswerLater
				// 
				this->chkUseAnswerLater->AutoSize = true;
				this->chkUseAnswerLater->Checked = true;
				this->chkUseAnswerLater->CheckState = System::Windows::Forms::CheckState::Checked;
				this->chkUseAnswerLater->Location = System::Drawing::Point(19, 150);
				this->chkUseAnswerLater->Name = L"chkUseAnswerLater";
				this->chkUseAnswerLater->Size = System::Drawing::Size(175, 17);
				this->chkUseAnswerLater->TabIndex = 4;
				this->chkUseAnswerLater->Text = L"Use this answer for the rest files";
				this->chkUseAnswerLater->UseVisualStyleBackColor = true;
				// 
				// pictureBox1
				// 
				this->pictureBox1->Image = MapWindow::Controls::Properties::Resources::getprojection_mismatch();
				this->pictureBox1->Location = System::Drawing::Point(11, 13);
				this->pictureBox1->Name = L"pictureBox1";
				this->pictureBox1->Size = System::Drawing::Size(32, 32);
				this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::AutoSize;
				this->pictureBox1->TabIndex = 5;
				this->pictureBox1->TabStop = false;
				// 
				// chkShowMismatchWarning
				// 
				this->chkShowMismatchWarning->AutoSize = true;
				this->chkShowMismatchWarning->Location = System::Drawing::Point(19, 176);
				this->chkShowMismatchWarning->Name = L"chkShowMismatchWarning";
				this->chkShowMismatchWarning->Size = System::Drawing::Size(133, 17);
				this->chkShowMismatchWarning->TabIndex = 6;
				this->chkShowMismatchWarning->Text = L"Never show this dialog";
				this->chkShowMismatchWarning->UseVisualStyleBackColor = true;
				// 
				// btnLayer
				// 
				this->btnLayer->Location = System::Drawing::Point(296, 19);
				this->btnLayer->Name = L"btnLayer";
				this->btnLayer->Size = System::Drawing::Size(63, 26);
				this->btnLayer->TabIndex = 10;
				this->btnLayer->Text = L"Details...";
				this->toolTip1->SetToolTip(this->btnLayer, L"See definition");
				this->btnLayer->UseVisualStyleBackColor = true;
				// 
				// frmProjectionMismatch
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->btnCancel;
				this->ClientSize = System::Drawing::Size(367, 212);
				this->Controls->Add(this->btnLayer);
				this->Controls->Add(this->chkShowMismatchWarning);
				this->Controls->Add(this->pictureBox1);
				this->Controls->Add(this->chkUseAnswerLater);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->btnOk);
				this->Controls->Add(this->listBox1);
				this->Controls->Add(this->lblMessage);
				this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
				this->MaximizeBox = false;
				this->MinimizeBox = false;
				this->Name = L"frmProjectionMismatch";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Projection mismatch";
				this->TopMost = true;
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->pictureBox1))->EndInit();
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
