#include "MapWindow.Controls.Projections.frmEnterProjection.h"
#include "../Classes/ProjectionClasses.h"
#include "../Classes/ProjectionDatabase.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			frmEnterProjection::frmEnterProjection(CoordinateSystem *coordSystem, IEnumerable<std::wstring> *list, ProjectionDatabase *database)
			{
				InitializeComponent();

				m_existingList = list;
				m_coordinateSystem = coordSystem;
				m_database = database;
			}

			void frmEnterProjection::btnOk_Click(std::any sender, EventArgs *e)
			{
				std::wstring MSG_INVALID_PROJECTION = L"Invalid projection";

				std::wstring text = this->textBox1->Text->Trim();
				MapWinGIS::GeoProjection *proj = new MapWinGIS::GeoProjection();
				if (!proj->ImportFromProj4(text))
				{
					if (!proj->ImportFromWKT(text))
					{
						MessageBox::Show(L"No valid proj4 or WKT string was entered.", MSG_INVALID_PROJECTION, MessageBoxButtons::OK, MessageBoxIcon::Information);
						return;
					}
				}

				MapWinGIS::GeoProjection *projBase = new MapWinGIS::GeoProjection();
				if (!projBase->ImportFromEPSG(m_coordinateSystem->Code))
				{
					MessageBox::Show(L"Failed to initialize the base projection.", MSG_INVALID_PROJECTION, MessageBoxButtons::OK, MessageBoxIcon::Error);
					return;
				}

				if (projBase->ExportToProj4() == text || projBase->ExportToWKT() == text)
				{
					MessageBox::Show(L"The dialect string is the same as base string", MSG_INVALID_PROJECTION, MessageBoxButtons::OK, MessageBoxIcon::Information);
					return;
				}

				// do we have this string already?
				if (m_existingList->Contains(text))
				{
					MessageBox::Show(L"The entered string is already present in the list.", MSG_INVALID_PROJECTION, MessageBoxButtons::OK, MessageBoxIcon::Information);
					return;
				}

				// do we have this string as a base one?
				IEnumerable<CoordinateSystem*> *list = m_database->getCoordinateSystems().Where([&] (std::any s)
				{
					return s->proj4 == text;
				});
				if (list->Count() > 0)
				{
					// no sense try to save it, base strings are processed first on loading all the same
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					MessageBox::Show(L"Current string is aready bound to another EPSG code as the base one: " + list->First()->Name + L"(" + list->First()->Code.ToString() + L")", MSG_INVALID_PROJECTION, MessageBoxButtons::OK, MessageBoxIcon::Information);
					return;
				}

				// is this really a dialect; user will be allowed to save as dialect CS with different parameters, 
				// as sometimes they differ insignificantly because of the rounding
				if (!proj->get_IsSameExt(projBase, m_coordinateSystem->getExtents(), 5))
				{
					if (MessageBox::Show(std::wstring(L"The base projection and its dialect have different transformation parameters.") + L"This can lead to incorrect disaply of data." + L"\r\n" + L"Do you want to save the dialect all the same?", L"Projection mismatch", MessageBoxButtons::YesNo, MessageBoxIcon::Warning) == System::Windows::Forms::DialogResult::No)
					{
						return;
					}
				}

				// TODO: check whether this dialect is used for some other EPSG code
				this->DialogResult = System::Windows::Forms::DialogResult::OK;
			}

			void frmEnterProjection::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmEnterProjection::InitializeComponent()
			{
				this->label1 = new System::Windows::Forms::Label();
				this->textBox1 = new System::Windows::Forms::TextBox();
				this->btnOk = new System::Windows::Forms::Button();
				this->button1 = new System::Windows::Forms::Button();
				this->SuspendLayout();
				// 
				// label1
				// 
				this->label1->AutoSize = true;
				this->label1->Location = System::Drawing::Point(12, 18);
				this->label1->Name = L"label1";
				this->label1->Size = System::Drawing::Size(371, 13);
				this->label1->TabIndex = 0;
				this->label1->Text = L"Enter proj4 or WKT string that should be identified by the current EPSG code:";
				// 
				// textBox1
				// 
				this->textBox1->Location = System::Drawing::Point(10, 43);
				this->textBox1->Multiline = true;
				this->textBox1->Name = L"textBox1";
				this->textBox1->Size = System::Drawing::Size(477, 168);
				this->textBox1->TabIndex = 1;
				// 
				// btnOk
				// 
				this->btnOk->Location = System::Drawing::Point(285, 217);
				this->btnOk->Name = L"btnOk";
				this->btnOk->Size = System::Drawing::Size(98, 26);
				this->btnOk->TabIndex = 2;
				this->btnOk->Text = L"Ok";
				this->btnOk->UseVisualStyleBackColor = true;
				this->btnOk->Click += new System::EventHandler(this->btnOk_Click);
				// 
				// button1
				// 
				this->button1->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->button1->Location = System::Drawing::Point(389, 217);
				this->button1->Name = L"button1";
				this->button1->Size = System::Drawing::Size(98, 26);
				this->button1->TabIndex = 3;
				this->button1->Text = L"Cancel";
				this->button1->UseVisualStyleBackColor = true;
				// 
				// frmEnterProjection
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->ClientSize = System::Drawing::Size(494, 248);
				this->Controls->Add(this->button1);
				this->Controls->Add(this->btnOk);
				this->Controls->Add(this->textBox1);
				this->Controls->Add(this->label1);
				this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
				this->MaximizeBox = false;
				this->MinimizeBox = false;
				this->Name = L"frmEnterProjection";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Enter projection:";
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
