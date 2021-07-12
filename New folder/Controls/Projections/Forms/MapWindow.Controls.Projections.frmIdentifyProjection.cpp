#include "MapWindow.Controls.Projections.frmIdentifyProjection.h"
#include "../../../MapWinInterfaces/Interfaces.h"
#include "../Classes/ProjectionClasses.h"
#include "../Classes/ProjectionDatabase.h"
#include "MapWindow.Controls.Projections.frmProjectionProperties.h"
#include "../Classes/Global.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			frmIdentifyProjection::frmIdentifyProjection(MapWindow::Interfaces::IMapWin *mapWin) : frmIdentifyProjection(mapWin, nullptr)
			{
			}

			frmIdentifyProjection::frmIdentifyProjection(MapWindow::Interfaces::IMapWin *mapWin, MapWinGIS::Extents *bounds)
			{
				InitializeComponent();

				if (mapWin == nullptr)
				{
					throw NullReferenceException("No reference to MapWindow was provided");
				}

				m_mapWin = mapWin;
				m_bounds = bounds;

				m_noEvents = true;
				cboLayer->DataSource = m_mapWin->getLayers()->Where([&] (std::any l)
				{
					!l::HideFromLegend;
				})->ToList();
				cboLayer->DisplayMember = L"Name";
				cboLayer->ValueMember = L"Handle";
				m_noEvents = false;

				if (cboLayer->Items->Count > 0)
				{
					cboLayer->SelectedIndex = 0;
					cboLayer_SelectedIndexChanged(nullptr, nullptr);
				}
			}

			void frmIdentifyProjection::cboLayer_SelectedIndexChanged(std::any sender, EventArgs *e)
			{
				if (m_noEvents)
				{
					return;
				}

				MapWindow::Interfaces::Layer *layer = m_mapWin->getLayers()[static_cast<int>(cboLayer->SelectedValue)];
				if (layer != nullptr)
				{
					textBox1->Text = layer->getProjection();
				}
			}

			void frmIdentifyProjection::listBox1_MouseDoubleClick(std::any sender, MouseEventArgs *e)
			{
				if (listBox1->SelectedItem != nullptr)
				{
					CoordinateSystem *cs = static_cast<CoordinateSystem*>(listBox1->SelectedItem);
					frmProjectionProperties *form = new frmProjectionProperties(cs, dynamic_cast<ProjectionDatabase*>(m_mapWin->getProjectionDatabase()));
					if (form->ShowDialog() == System::Windows::Forms::DialogResult::OK)
					{
						// do something
					}
					delete form;
				}
			}

			void frmIdentifyProjection::btnStart_Click(std::any sender, EventArgs *e)
			{
				if (textBox1->Text == L"")
				{
					Globals::MessageBoxInformation(L"No input projection is specified", L"Enter projection");
					return;
				}

				MapWinGIS::GeoProjection *proj = new MapWinGIS::GeoProjection();
				if (!proj->ImportFromProj4(textBox1->Text))
				{
					if (!proj->ImportFromWKT(textBox1->Text))
					{
						if (!proj->ImportFromESRI(textBox1->Text))
						{
							Globals::MessageBoxInformation(L"The string can't be identified as one of the following formats: proj4, OGC WKT, ESRI WKT", L"Invalid projection");
							return;
						}
					}
				}

				ProjectionDatabase *db = dynamic_cast<ProjectionDatabase*>(m_mapWin->getProjectionDatabase());
				if (db == nullptr)
				{
					Globals::MessageBoxInformation(L"Projection database wasn't loaded", L"Database inaccessible");
					return;
				}
				else
				{
					listBox1->Items->Clear();

					CoordinateSystem *cs = db->GetCoordinateSystem(proj, ProjectionSearchType::UseDialects);
					if (cs != nullptr)
					{
						// easy case - it was found by name
						listBox1->Items->Add(cs);
						Globals::MessageBoxExlamation(L"Projection was identified.", L"Success");
						return;
					}

					if (listBox1->Items->Count == 0 || !chkBreak->Checked)
					{
						Cursor *oldCursor = this->Cursor;
						this->Cursor = Cursors::WaitCursor;

						try
						{
							// difficult one
							MapWinGIS::GeoProjection *projTest = new MapWinGIS::GeoProjection();
							bool isSame = false;

							if (proj->IsGeographic)
							{
								for (auto gcs : db->getGeographicCS())
								{
									if (projTest->ImportFromProj4(gcs->proj4))
									{
										if (m_bounds != nullptr)
										{
											isSame = projTest->get_IsSameExt(proj, m_bounds, 6);
										}
										else
										{
											isSame = projTest->get_IsSame(proj);
										}
										if (isSame)
										{
											listBox1->Items->Add(gcs);
											if (chkBreak->Checked)
											{
												break;
											}
										}
									}
								}
							}
							else if (proj->IsProjected)
							{
								System::Diagnostics::Stopwatch *watch = new System::Diagnostics::Stopwatch();
								watch->Start();
								int count = 0;
								for (auto pcs : db->getProjectedCS())
								{

									if (projTest->ImportFromProj4(pcs->proj4))
									{
										count++;
										if (m_bounds != nullptr)
										{
											isSame = projTest->get_IsSameExt(proj, m_bounds, 6);
										}
										else
										{
											isSame = projTest->get_IsSame(proj);
										}

										if (isSame)
										{
											listBox1->Items->Add(pcs);
											if (chkBreak->Checked)
											{
												break;
											}
										}
									}
								}
							}
						}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to the exception 'finally' clause:
						finally
						{
							this->Cursor = oldCursor;
						}
					}

					if (listBox1->Items->Count == 0)
					{
						Globals::MessageBoxExlamation(L"Projection isn't present in the database", L"Unknown projection");
					}
					else
					{
						Globals::MessageBoxExlamation(L"Projection wasn't identified. One of the listed projections could be the right one", L"Results");
					}
				}
			}

			void frmIdentifyProjection::btnUpdateDb_Click(std::any sender, EventArgs *e)
			{
				ProjectionDatabase *db = static_cast<ProjectionDatabase*>(m_mapWin->getProjectionDatabase());
				if (db != nullptr)
				{
					db->UpdateProj4Strings(db->getName());
				}
			}

			void frmIdentifyProjection::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmIdentifyProjection::InitializeComponent()
			{
				this->textBox1 = new System::Windows::Forms::TextBox();
				this->label1 = new System::Windows::Forms::Label();
				this->label2 = new System::Windows::Forms::Label();
				this->btnStart = new System::Windows::Forms::Button();
				this->btnCancel = new System::Windows::Forms::Button();
				this->label3 = new System::Windows::Forms::Label();
				this->cboLayer = new System::Windows::Forms::ComboBox();
				this->chkBreak = new System::Windows::Forms::CheckBox();
				this->listBox1 = new System::Windows::Forms::ListBox();
				this->lblStandard = new System::Windows::Forms::Label();
				this->SuspendLayout();
				// 
				// textBox1
				// 
				this->textBox1->Location = System::Drawing::Point(10, 92);
				this->textBox1->Multiline = true;
				this->textBox1->Name = L"textBox1";
				this->textBox1->ReadOnly = true;
				this->textBox1->Size = System::Drawing::Size(419, 77);
				this->textBox1->TabIndex = 0;
				// 
				// label1
				// 
				this->label1->AutoSize = true;
				this->label1->Location = System::Drawing::Point(12, 76);
				this->label1->Name = L"label1";
				this->label1->Size = System::Drawing::Size(85, 13);
				this->label1->TabIndex = 1;
				this->label1->Text = L"Projection string:";
				// 
				// label2
				// 
				this->label2->AutoSize = true;
				this->label2->Location = System::Drawing::Point(12, 184);
				this->label2->Name = L"label2";
				this->label2->Size = System::Drawing::Size(45, 13);
				this->label2->TabIndex = 3;
				this->label2->Text = L"Results:";
				// 
				// btnStart
				// 
				this->btnStart->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnStart->Location = System::Drawing::Point(221, 301);
				this->btnStart->Name = L"btnStart";
				this->btnStart->Size = System::Drawing::Size(101, 26);
				this->btnStart->TabIndex = 4;
				this->btnStart->Text = L"Identify";
				this->btnStart->UseVisualStyleBackColor = true;
				this->btnStart->Click += new System::EventHandler(this->btnStart_Click);
				// 
				// btnCancel
				// 
				this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnCancel->Location = System::Drawing::Point(328, 301);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = System::Drawing::Size(101, 26);
				this->btnCancel->TabIndex = 5;
				this->btnCancel->Text = L"Cancel";
				this->btnCancel->UseVisualStyleBackColor = true;
				// 
				// label3
				// 
				this->label3->AutoSize = true;
				this->label3->Location = System::Drawing::Point(12, 21);
				this->label3->Name = L"label3";
				this->label3->Size = System::Drawing::Size(65, 13);
				this->label3->TabIndex = 9;
				this->label3->Text = L"Select layer:";
				// 
				// cboLayer
				// 
				this->cboLayer->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
				this->cboLayer->FormattingEnabled = true;
				this->cboLayer->Location = System::Drawing::Point(12, 37);
				this->cboLayer->Name = L"cboLayer";
				this->cboLayer->Size = System::Drawing::Size(252, 21);
				this->cboLayer->TabIndex = 10;
				this->cboLayer->SelectedIndexChanged += new System::EventHandler(this->cboLayer_SelectedIndexChanged);
				// 
				// chkBreak
				// 
				this->chkBreak->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->chkBreak->AutoSize = true;
				this->chkBreak->Location = System::Drawing::Point(15, 307);
				this->chkBreak->Name = L"chkBreak";
				this->chkBreak->Size = System::Drawing::Size(117, 17);
				this->chkBreak->TabIndex = 11;
				this->chkBreak->Text = L"Break at first match";
				this->chkBreak->UseVisualStyleBackColor = true;
				// 
				// listBox1
				// 
				this->listBox1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->listBox1->FormattingEnabled = true;
				this->listBox1->Location = System::Drawing::Point(10, 203);
				this->listBox1->Name = L"listBox1";
				this->listBox1->Size = System::Drawing::Size(418, 82);
				this->listBox1->TabIndex = 12;
				this->listBox1->MouseDoubleClick += new System::Windows::Forms::MouseEventHandler(this->listBox1_MouseDoubleClick);
				// 
				// lblStandard
				// 
				this->lblStandard->AutoSize = true;
				this->lblStandard->Location = System::Drawing::Point(344, 76);
				this->lblStandard->Name = L"lblStandard";
				this->lblStandard->Size = System::Drawing::Size(82, 13);
				this->lblStandard->TabIndex = 13;
				this->lblStandard->Text = L"Standard format";
				this->lblStandard->Visible = false;
				// 
				// frmIdentifyProjection
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->btnCancel;
				this->ClientSize = System::Drawing::Size(438, 334);
				this->Controls->Add(this->lblStandard);
				this->Controls->Add(this->listBox1);
				this->Controls->Add(this->chkBreak);
				this->Controls->Add(this->cboLayer);
				this->Controls->Add(this->label3);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->btnStart);
				this->Controls->Add(this->label2);
				this->Controls->Add(this->label1);
				this->Controls->Add(this->textBox1);
				this->MaximizeBox = false;
				this->MinimizeBox = false;
				this->MinimumSize = System::Drawing::Size(454, 372);
				this->Name = L"frmIdentifyProjection";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Identify projection";
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
