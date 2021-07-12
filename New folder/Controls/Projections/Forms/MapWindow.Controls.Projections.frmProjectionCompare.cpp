#include "MapWindow.Controls.Projections.frmProjectionCompare.h"
#include "../Classes/ProjectionDatabase.h"
#include "../Classes/ProjectionClasses.h"
#include "MapWindow.Controls.Projections.frmProjectionProperties.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			frmProjectionCompare::frmProjectionCompare(MapWinGIS::GeoProjection *projectProj, MapWinGIS::GeoProjection *layerProj, ProjectionDatabase *database)
			{
				InitializeComponent();

				m_projectProj = projectProj;
				m_layerProj = layerProj;
				m_database = database;

				this->lblProject->Text = L"Project: " + projectProj->Name;
				this->lblLayer->Text = L"Layer: " + layerProj->Name;

				this->txtProject->Text = projectProj->ExportToProj4();
				this->txtLayer->Text = layerProj->ExportToProj4();

				this->btnLayer->Click += [&] (std::any sender, EventArgs *e)
				{
					this->ShowProjectionProperties(m_layerProj);
				};

				this->btnProject->Click += [&] (std::any sender, EventArgs *e)
				{
					this->ShowProjectionProperties(m_projectProj);
				};
			}

			void frmProjectionCompare::ShowProjectionProperties(MapWinGIS::GeoProjection *proj)
			{
				if (proj == nullptr || proj->IsEmpty)
				{
					return;
				}

				CoordinateSystem *cs = nullptr;
				if (m_database != nullptr)
				{
					cs = m_database->GetCoordinateSystem(proj, ProjectionSearchType::Enhanced);
				}

				if (cs != nullptr)
				{
					frmProjectionProperties *form = new frmProjectionProperties(cs, m_database);
					form->ShowDialog(this);
					delete form;
				}
				else
				{
					frmProjectionProperties *form = new frmProjectionProperties(proj);
					form->ShowDialog(this);
					delete form;
				}
			}

			void frmProjectionCompare::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmProjectionCompare::InitializeComponent()
			{
				this->lblLayer = new System::Windows::Forms::Label();
				this->lblProject = new System::Windows::Forms::Label();
				this->txtProject = new System::Windows::Forms::TextBox();
				this->txtLayer = new System::Windows::Forms::TextBox();
				this->btnLayer = new System::Windows::Forms::Button();
				this->btnOk = new System::Windows::Forms::Button();
				this->btnProject = new System::Windows::Forms::Button();
				this->chkWkt = new System::Windows::Forms::CheckBox();
				this->SuspendLayout();
				// 
				// lblLayer
				// 
				this->lblLayer->Location = System::Drawing::Point(8, 143);
				this->lblLayer->Name = L"lblLayer";
				this->lblLayer->Size = System::Drawing::Size(349, 18);
				this->lblLayer->TabIndex = 14;
				this->lblLayer->Text = L"Layer:";
				// 
				// lblProject
				// 
				this->lblProject->Location = System::Drawing::Point(8, 16);
				this->lblProject->Name = L"lblProject";
				this->lblProject->Size = System::Drawing::Size(349, 18);
				this->lblProject->TabIndex = 13;
				this->lblProject->Text = L"Project:";
				// 
				// txtProject
				// 
				this->txtProject->Location = System::Drawing::Point(10, 41);
				this->txtProject->Multiline = true;
				this->txtProject->Name = L"txtProject";
				this->txtProject->Size = System::Drawing::Size(442, 77);
				this->txtProject->TabIndex = 18;
				// 
				// txtLayer
				// 
				this->txtLayer->Location = System::Drawing::Point(11, 168);
				this->txtLayer->Multiline = true;
				this->txtLayer->Name = L"txtLayer";
				this->txtLayer->Size = System::Drawing::Size(442, 77);
				this->txtLayer->TabIndex = 19;
				// 
				// btnLayer
				// 
				this->btnLayer->Location = System::Drawing::Point(363, 137);
				this->btnLayer->Name = L"btnLayer";
				this->btnLayer->Size = System::Drawing::Size(89, 24);
				this->btnLayer->TabIndex = 20;
				this->btnLayer->Text = L"Details...";
				this->btnLayer->UseVisualStyleBackColor = true;
				// 
				// btnOk
				// 
				this->btnOk->DialogResult = System::Windows::Forms::DialogResult::OK;
				this->btnOk->Location = System::Drawing::Point(363, 251);
				this->btnOk->Name = L"btnOk";
				this->btnOk->Size = System::Drawing::Size(89, 26);
				this->btnOk->TabIndex = 21;
				this->btnOk->Text = L"Close";
				this->btnOk->UseVisualStyleBackColor = true;
				// 
				// btnProject
				// 
				this->btnProject->Location = System::Drawing::Point(363, 10);
				this->btnProject->Name = L"btnProject";
				this->btnProject->Size = System::Drawing::Size(89, 24);
				this->btnProject->TabIndex = 22;
				this->btnProject->Text = L"Details...";
				this->btnProject->UseVisualStyleBackColor = true;
				// 
				// chkWkt
				// 
				this->chkWkt->AutoSize = true;
				this->chkWkt->Location = System::Drawing::Point(12, 257);
				this->chkWkt->Name = L"chkWkt";
				this->chkWkt->Size = System::Drawing::Size(79, 17);
				this->chkWkt->TabIndex = 23;
				this->chkWkt->Text = L"WKT string";
				this->chkWkt->UseVisualStyleBackColor = true;
				this->chkWkt->Visible = false;
				// 
				// frmProjectionCompare
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->btnOk;
				this->ClientSize = System::Drawing::Size(462, 284);
				this->Controls->Add(this->chkWkt);
				this->Controls->Add(this->btnProject);
				this->Controls->Add(this->btnOk);
				this->Controls->Add(this->btnLayer);
				this->Controls->Add(this->txtLayer);
				this->Controls->Add(this->txtProject);
				this->Controls->Add(this->lblLayer);
				this->Controls->Add(this->lblProject);
				this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
				this->Name = L"frmProjectionCompare";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Projection mismatch";
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
