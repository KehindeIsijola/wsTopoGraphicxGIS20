#include "MapWindow.Controls.Projections.frmChooseProjection.h"
#include "../../../MapWinInterfaces/Interfaces.h"
#include "../Classes/ProjectionDatabase.h"
#include "../Controls/ProjectionTreeView.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			frmChooseProjection::frmChooseProjection(MapWindow::Interfaces::IMapWin *mapWin)
			{
				InitializeComponent();
				if (projectionTreeView1->InitializeByExePath(Application->ExecutablePath, mapWin))
				{
					this->projectionTreeView1->RefreshList();
				}
			}

			frmChooseProjection::frmChooseProjection(ProjectionDatabase *database, MapWindow::Interfaces::IMapWin *mapWin)
			{
				InitializeComponent();
				if (projectionTreeView1->Initialize(database, mapWin))
				{
					this->projectionTreeView1->RefreshList();
				}
			}

			void frmChooseProjection::btnOk_Click(std::any sender, EventArgs *e)
			{
				if (projectionTreeView1->getSelectedCoordinateSystem() != nullptr)
				{
					this->DialogResult = System::Windows::Forms::DialogResult::OK;
				}
				else
				{
					MessageBox::Show(L"No projection is selected", L"Select projection", MessageBoxButtons::OK, MessageBoxIcon::Information);
				}
			}

			void frmChooseProjection::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmChooseProjection::InitializeComponent()
			{
				this->components = new System::ComponentModel::Container();
				this->btnOk = new System::Windows::Forms::Button();
				this->btnCancel = new System::Windows::Forms::Button();
				this->label1 = new System::Windows::Forms::Label();
				this->projectionTreeView1 = new MapWindow::Controls::Projections::ProjectionTreeView();
				this->SuspendLayout();
				// 
				// btnOk
				// 
				this->btnOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnOk->Location = System::Drawing::Point(237, 406);
				this->btnOk->Margin = System::Windows::Forms::Padding(2);
				this->btnOk->Name = L"btnOk";
				this->btnOk->Size = System::Drawing::Size(104, 26);
				this->btnOk->TabIndex = 1;
				this->btnOk->Text = L"Ok";
				this->btnOk->UseVisualStyleBackColor = true;
				this->btnOk->Click += new System::EventHandler(this->btnOk_Click);
				// 
				// btnCancel
				// 
				this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnCancel->Location = System::Drawing::Point(345, 406);
				this->btnCancel->Margin = System::Windows::Forms::Padding(2);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = System::Drawing::Size(104, 26);
				this->btnCancel->TabIndex = 2;
				this->btnCancel->Text = L"Cancel";
				this->btnCancel->UseVisualStyleBackColor = true;
				// 
				// label1
				// 
				this->label1->AutoSize = true;
				this->label1->Location = System::Drawing::Point(12, 18);
				this->label1->Name = L"label1";
				this->label1->Size = System::Drawing::Size(272, 13);
				this->label1->TabIndex = 3;
				this->label1->Text = L"Choose coordinate system and projection for the project:";
				// 
				// projectionTreeView1
				// 
				this->projectionTreeView1->setAnchor((static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right))));
				this->projectionTreeView1->setImageIndex(0);
				this->projectionTreeView1->setLocation(System::Drawing::Point(4, 49));
				this->projectionTreeView1->setName(L"projectionTreeView1");
				this->projectionTreeView1->setSelectedImageIndex(0);
				this->projectionTreeView1->setSize(System::Drawing::Size(445, 352));
				this->projectionTreeView1->setTabIndex(0);
				// 
				// frmChooseProjection
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->ClientSize = System::Drawing::Size(456, 435);
				this->Controls->Add(this->label1);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->btnOk);
				this->Controls->Add(this->projectionTreeView1);
				this->MinimizeBox = false;
				this->Name = L"frmChooseProjection";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Select Projection";
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
