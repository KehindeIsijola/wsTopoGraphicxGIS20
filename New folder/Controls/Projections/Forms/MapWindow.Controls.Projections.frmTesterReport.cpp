#include "MapWindow.Controls.Projections.frmTesterReport.h"
#include "../Classes/Global.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			frmTesterReport::frmTesterReport()
			{
				InitializeComponent();
			}

			int frmTesterReport::getMismatchedCount() const
			{
				return listView1->Items->Count;
			}

			void frmTesterReport::InitProgress(MapWinGIS::GeoProjection *proj)
			{
				this->Text = L"Reprojecting";
				this->label1->Text = L"Reprojection of files is performed.";
				this->SetProjectProjection(proj, ReportType::Loading);
				this->lblProjection->Visible = false;
				this->Show();
			}

			void frmTesterReport::ShowReport(MapWinGIS::GeoProjection *proj, const std::wstring &message, ReportType type)
			{
				this->Text = type == ReportType::Loading ? L"Projection checking results" : L"Projection assignment results";
				this->SetProjectProjection(proj, type);
				this->ShowReportCore(proj, message);
				this->ShowDialog();
			}

			void frmTesterReport::ShowReportCore(MapWinGIS::GeoProjection *proj, const std::wstring &message)
			{
				if (message == L"")
				{
					message = L"The following files were affected because of the projection mismatch or absence:";
				}

				this->label1->Text = message;
				this->lblProjection->Visible = true;
				this->lblFile->Visible = false;
				this->progressBar1->Visible = false;
				this->button1->Visible = true;
				if (this->Visible)
				{
					this->Visible = false;
				}
			}

			void frmTesterReport::SetProjectProjection(MapWinGIS::GeoProjection *proj, ReportType reportType)
			{
				std::wstring suffix = L"Target projection: ";

				if (proj == nullptr || proj->IsEmpty)
				{
					lblProjection->Text = suffix + L"not defined";
				}
				else
				{
					lblProjection->Text = suffix + proj->Name;
				}
			}

			void frmTesterReport::AddFile(const std::wstring &filename, const std::wstring &projection, ProjectionOperaion operation, const std::wstring &newName)
			{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
				std::wstring s = operation.ToString();
				switch (operation)
				{
					case ProjectionOperaion::AbsenceIgnored:
						s = L"Absence ignored";
						break;
					case ProjectionOperaion::MismatchIgnored:
						s = L"Mismatch ignored";
						break;
					case ProjectionOperaion::FailedToReproject:
						s = L"Failed to reproject";
						break;
				}

				ListViewItem *item = listView1->Items->Add(FileSystem::getFileName(filename));
				item->SubItems->Add(projection == L"" ? L"none" : projection);
				item->SubItems->Add(s);
				item->SubItems->Add(FileSystem::getFileName(newName));

				if (operation == ProjectionOperaion::Skipped || operation == ProjectionOperaion::FailedToReproject)
				{
					MapWinGIS::GlobalSettings *settings = new MapWinGIS::GlobalSettings();
					item->SubItems->Add(settings->GdalReprojectionErrorMsg);
				}
				else
				{
					item->SubItems->Add(L"");
				}
				listView1->Refresh();
				Globals::AutoResizeColumns(this->listView1);
				Application->DoEvents();
			}

			void frmTesterReport::ShowFilename(const std::wstring &filename)
			{
				lblFile->Text = L"File: " + filename;
				lblFile->Visible = true;
				this->progressBar1->Visible = true;
				this->Refresh();
				Application->DoEvents();
			}

			void frmTesterReport::ClearFilename()
			{
				lblFile->Visible = false;
				this->progressBar1->Visible = false;
			}

			void frmTesterReport::Progress(const std::wstring &KeyOfSender, int Percent, const std::wstring &Message)
			{
				this->progressBar1->Value = Percent;
			}

			void frmTesterReport::Error(const std::wstring &KeyOfSender, const std::wstring &ErrorMsg)
			{
				// do nothing
				//throw new NotImplementedException();
			}

			void frmTesterReport::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmTesterReport::InitializeComponent()
			{
				this->label1 = new System::Windows::Forms::Label();
				this->lblProjection = new System::Windows::Forms::Label();
				this->progressBar1 = new System::Windows::Forms::ProgressBar();
				this->lblFile = new System::Windows::Forms::Label();
				this->button1 = new System::Windows::Forms::Button();
				this->listView1 = new System::Windows::Forms::ListView();
				this->columnHeader1 = new System::Windows::Forms::ColumnHeader();
				this->columnHeader2 = new System::Windows::Forms::ColumnHeader();
				this->columnHeader3 = new System::Windows::Forms::ColumnHeader();
				this->columnHeader4 = new System::Windows::Forms::ColumnHeader();
				this->columnHeader5 = new System::Windows::Forms::ColumnHeader();
				this->SuspendLayout();
				// 
				// label1
				// 
				this->label1->AutoSize = true;
				this->label1->Location = System::Drawing::Point(12, 18);
				this->label1->Name = L"label1";
				this->label1->Size = System::Drawing::Size(388, 13);
				this->label1->TabIndex = 1;
				this->label1->Text = L"The following files were affected because of the projection mismatch or absence:";
				// 
				// lblProjection
				// 
				this->lblProjection->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->lblProjection->AutoSize = true;
				this->lblProjection->Location = System::Drawing::Point(12, 240);
				this->lblProjection->Name = L"lblProjection";
				this->lblProjection->Size = System::Drawing::Size(178, 13);
				this->lblProjection->TabIndex = 2;
				this->lblProjection->Text = L"Project projection: <set dynamically>";
				// 
				// progressBar1
				// 
				this->progressBar1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->progressBar1->Location = System::Drawing::Point(402, 240);
				this->progressBar1->Name = L"progressBar1";
				this->progressBar1->Size = System::Drawing::Size(180, 13);
				this->progressBar1->TabIndex = 3;
				// 
				// lblFile
				// 
				this->lblFile->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->lblFile->AutoSize = true;
				this->lblFile->Location = System::Drawing::Point(12, 240);
				this->lblFile->Name = L"lblFile";
				this->lblFile->Size = System::Drawing::Size(112, 13);
				this->lblFile->TabIndex = 4;
				this->lblFile->Text = L"File: <set dynamically>";
				// 
				// button1
				// 
				this->button1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->button1->DialogResult = System::Windows::Forms::DialogResult::OK;
				this->button1->Location = System::Drawing::Point(493, 234);
				this->button1->Name = L"button1";
				this->button1->Size = System::Drawing::Size(89, 24);
				this->button1->TabIndex = 6;
				this->button1->Text = L"Close";
				this->button1->UseVisualStyleBackColor = true;
				this->button1->Visible = false;
				// 
				// listView1
				// 
				this->listView1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->listView1->Columns->AddRange({this->columnHeader1, this->columnHeader2, this->columnHeader3, this->columnHeader4, this->columnHeader5});
				this->listView1->FullRowSelect = true;
				this->listView1->GridLines = true;
				this->listView1->HeaderStyle = System::Windows::Forms::ColumnHeaderStyle::Nonclickable;
				this->listView1->Location = System::Drawing::Point(11, 43);
				this->listView1->Name = L"listView1";
				this->listView1->Size = System::Drawing::Size(571, 185);
				this->listView1->TabIndex = 7;
				this->listView1->UseCompatibleStateImageBehavior = false;
				this->listView1->View = System::Windows::Forms::View::Details;
				// 
				// columnHeader1
				// 
				this->columnHeader1->Text = L"Filename";
				this->columnHeader1->Width = 100;
				// 
				// columnHeader2
				// 
				this->columnHeader2->Text = L"Initial projection";
				this->columnHeader2->Width = 100;
				// 
				// columnHeader3
				// 
				this->columnHeader3->Text = L"Operation";
				this->columnHeader3->Width = 100;
				// 
				// columnHeader4
				// 
				this->columnHeader4->Text = L"New filename";
				this->columnHeader4->Width = 120;
				// 
				// columnHeader5
				// 
				this->columnHeader5->Text = L"Error info";
				this->columnHeader5->Width = 130;
				// 
				// frmTesterReport
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->button1;
				this->ClientSize = System::Drawing::Size(588, 267);
				this->ControlBox = false;
				this->Controls->Add(this->progressBar1);
				this->Controls->Add(this->listView1);
				this->Controls->Add(this->button1);
				this->Controls->Add(this->lblFile);
				this->Controls->Add(this->label1);
				this->Controls->Add(this->lblProjection);
				this->MinimizeBox = false;
				this->Name = L"frmTesterReport";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
				this->Text = L"Projection Mismatch Report";
				this->TopMost = true;
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
