#include "MapWindow.Controls.Geocoding.GeoCoderControl.h"
#include "Placemark.h"
#include "GeoCoder.h"
#include "GeoCoderStatusCode.h"
#include "Point2D.h"

using namespace MapWinGIS;
namespace MapWindow
{
	namespace Controls
	{
		namespace Geocoding
		{

			GeoCoderControl::GeoCoderControl()
			{
				InitializeComponent();
				this->txtFind->KeyPress += new KeyPressEventHandler(txtFind_KeyPress);
				this->txtLat->KeyPress += new KeyPressEventHandler(txtLat_KeyPress);
				this->txtLong->KeyPress += new KeyPressEventHandler(txtLat_KeyPress);
			}

			void GeoCoderControl::setAxMap(AxMapWinGIS::AxMap *value)
			{
				#if defined(OCX_VERSION49)
				this->map = value;
				if (map != nullptr)
				{
					map->ExtentsChanged += [&] (std::any sender, EventArgs *e)
					{
						this->txtLat->Text = L"";
						this->txtLong->Text = L"";
						Extents *ext = map->GeographicExtents;
						if (ext != nullptr)
						{
							this->txtLat->Text = ((ext->yMax + ext->yMin) / 2.0).ToString(L"0.0000000");
							this->txtLong->Text = ((ext->xMax + ext->xMin) / 2.0).ToString(L"0.0000000");
						}
					};
				}
				#endif
			}

			void GeoCoderControl::txtLat_KeyPress(std::any sender, KeyPressEventArgs *e)
			{
				if (static_cast<Keys>(e->KeyChar) == Keys::Enter)
				{
					this->txtFind->Text = L"";
					this->listBox1->DataSource = nullptr;
					double lat, lng;
					try
					{
						double::TryParse(txtLat->Text, lat);
						double::TryParse(txtLong->Text, lng);

						std::vector<Placemark*> list;
						Point2D tempVar(lat, lng);
						GeoCoderStatusCode status = GeoCoder::GetPlacemarks(&tempVar, list);

						if (status == GeoCoderStatusCode::G_GEO_SUCCESS)
						{
							this->listBox1->DataSource = list;
						}

						this->UpdateMapPosition(lat, lng);
					}
					catch (const std::runtime_error &ex)
					{
						MessageBox::Show(L"Invalid format");
					}
				}
			}

			void GeoCoderControl::txtFind_KeyPress(std::any sender, KeyPressEventArgs *e)
			{
				if (static_cast<Keys>(e->KeyChar) == Keys::Enter)
				{
					this->listBox1->DataSource = nullptr;
					std::vector<Point2D*> points;
					GeoCoderStatusCode status = GeoCoder::GetPoints(txtFind->Text, points);
					if (status == GeoCoderStatusCode::G_GEO_SUCCESS && points.size() > 0)
					{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
						this->txtLat->Text = points[0]->getLat().ToString();
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
						this->txtLong->Text = points[0]->getLng().ToString();
						this->UpdateMapPosition(points[0]->getLat(), points[0]->getLng());

						if (this->chkShowAll->Checked)
						{
							ParameterizedThreadStart start = [&] (std::any obj) {ShowAll(obj);};
							Thread *thread = new Thread(start);
							thread->Priority = ThreadPriority::BelowNormal;
							thread->IsBackground = true;
							thread->Start(points);
						}
						else
						{
							this->listBox1->DataSource = points;
						}
					}
				}
			}

			void GeoCoderControl::ShowAll(std::any obj)
			{
				std::vector<Point2D*> points = dynamic_cast<std::vector<Point2D*>>(obj);
				if (points.empty())
				{
					return;
				}

				GeoCoderStatusCode status = GeoCoderStatusCode::Unknow;
				std::vector<Placemark*> list;
				for (auto pnt : points)
				{
					Placemark *place = GeoCoder::GetPlacemark(pnt, status);
					place->setLocation(pnt);
					list.push_back(place);
				}
				this->listBox1->DataSource = list;
			}

			void GeoCoderControl::UpdateMapPosition(double lat, double lng)
			{
				#if defined(OCX_VERSION49)
				if (this->map != nullptr)
				{
					Extents *ext = map->GeographicExtents;
					if (ext != nullptr)
					{
						double dx = (ext->xMax - ext->xMin) / 2.0;
						double dy = (ext->yMax - ext->yMin) / 2.0;
						ext->SetBounds(lng - dx, lat - dy, 0.0, lng + dx, lat + dy, 0.0);
						map->SetGeographicExtents(ext);
					}
				}
				#endif
			}

			void GeoCoderControl::listBox1_MouseDoubleClick_1(std::any sender, MouseEventArgs *e)
			{
				#if defined(OCX_VERSION49)    
				if (listBox1->SelectedItem != nullptr)
				{
					if (dynamic_cast<Point2D*>(listBox1->SelectedItem) != nullptr)
					{
						Point2D *pnt = dynamic_cast<Point2D*>(listBox1->SelectedItem);
						this->UpdateMapPosition(pnt->getLat(), pnt->getLng());
					}
					else if (dynamic_cast<Placemark*>(listBox1->SelectedItem) != nullptr)
					{
						Placemark *place = dynamic_cast<Placemark*>(listBox1->SelectedItem);
						if (place->getLocation() != nullptr)
						{
							this->UpdateMapPosition(place->getLocation()->getLat(), place->getLocation()->getLng());
						}
					}
				}
				#endif
			}

			void GeoCoderControl::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void GeoCoderControl::InitializeComponent()
			{
				this->label1 = new System::Windows::Forms::Label();
				this->txtFind = new System::Windows::Forms::TextBox();
				this->label2 = new System::Windows::Forms::Label();
				this->label3 = new System::Windows::Forms::Label();
				this->txtLong = new System::Windows::Forms::TextBox();
				this->txtLat = new System::Windows::Forms::TextBox();
				this->label4 = new System::Windows::Forms::Label();
				this->label5 = new System::Windows::Forms::Label();
				this->chkShowAll = new System::Windows::Forms::CheckBox();
				this->listBox1 = new System::Windows::Forms::ListBox();
				this->label6 = new System::Windows::Forms::Label();
				this->SuspendLayout();
				// 
				// label1
				// 
				this->label1->AutoSize = true;
				this->label1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label1->Location = System::Drawing::Point(10, 80);
				this->label1->Name = L"label1";
				this->label1->Size = System::Drawing::Size(27, 13);
				this->label1->TabIndex = 0;
				this->label1->Text = L"Find";
				// 
				// txtFind
				// 
				this->txtFind->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->txtFind->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->txtFind->Location = System::Drawing::Point(43, 77);
				this->txtFind->Name = L"txtFind";
				this->txtFind->Size = System::Drawing::Size(266, 20);
				this->txtFind->TabIndex = 2;
				// 
				// label2
				// 
				this->label2->AutoSize = true;
				this->label2->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label2->Location = System::Drawing::Point(10, 18);
				this->label2->Name = L"label2";
				this->label2->Size = System::Drawing::Size(45, 13);
				this->label2->TabIndex = 2;
				this->label2->Text = L"Latitude";
				// 
				// label3
				// 
				this->label3->AutoSize = true;
				this->label3->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label3->Location = System::Drawing::Point(10, 48);
				this->label3->Name = L"label3";
				this->label3->Size = System::Drawing::Size(54, 13);
				this->label3->TabIndex = 3;
				this->label3->Text = L"Longitude";
				// 
				// txtLong
				// 
				this->txtLong->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->txtLong->Location = System::Drawing::Point(81, 45);
				this->txtLong->Name = L"txtLong";
				this->txtLong->Size = System::Drawing::Size(87, 20);
				this->txtLong->TabIndex = 1;
				// 
				// txtLat
				// 
				this->txtLat->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->txtLat->Location = System::Drawing::Point(81, 15);
				this->txtLat->Name = L"txtLat";
				this->txtLat->Size = System::Drawing::Size(87, 20);
				this->txtLat->TabIndex = 0;
				// 
				// label4
				// 
				this->label4->AutoSize = true;
				this->label4->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label4->Location = System::Drawing::Point(184, 18);
				this->label4->Name = L"label4";
				this->label4->Size = System::Drawing::Size(28, 13);
				this->label4->TabIndex = 7;
				this->label4->Text = L"deg.";
				// 
				// label5
				// 
				this->label5->AutoSize = true;
				this->label5->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label5->Location = System::Drawing::Point(184, 48);
				this->label5->Name = L"label5";
				this->label5->Size = System::Drawing::Size(28, 13);
				this->label5->TabIndex = 8;
				this->label5->Text = L"deg.";
				// 
				// chkShowAll
				// 
				this->chkShowAll->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->chkShowAll->AutoSize = true;
				this->chkShowAll->Checked = true;
				this->chkShowAll->CheckState = System::Windows::Forms::CheckState::Checked;
				this->chkShowAll->Location = System::Drawing::Point(13, 253);
				this->chkShowAll->Name = L"chkShowAll";
				this->chkShowAll->Size = System::Drawing::Size(167, 17);
				this->chkShowAll->TabIndex = 9;
				this->chkShowAll->Text = L"Reverse geocoding for results";
				this->chkShowAll->UseVisualStyleBackColor = true;
				// 
				// listBox1
				// 
				this->listBox1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->listBox1->Font = new System::Drawing::Font(L"Courier New", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->listBox1->FormattingEnabled = true;
				this->listBox1->ItemHeight = 14;
				this->listBox1->Location = System::Drawing::Point(13, 129);
				this->listBox1->Name = L"listBox1";
				this->listBox1->Size = System::Drawing::Size(296, 116);
				this->listBox1->TabIndex = 10;
				this->listBox1->MouseDoubleClick += new System::Windows::Forms::MouseEventHandler(this->listBox1_MouseDoubleClick_1);
				// 
				// label6
				// 
				this->label6->AutoSize = true;
				this->label6->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label6->Location = System::Drawing::Point(41, 100);
				this->label6->Name = L"label6";
				this->label6->Size = System::Drawing::Size(270, 13);
				this->label6->TabIndex = 11;
				this->label6->Text = L"(type location, e.g. Rome or New York, and press Enter)";
				// 
				// GeoCoderControl
				// 
				this->setAutoScaleDimensions(System::Drawing::SizeF(6.0F, 13.0F));
				this->setAutoScaleMode(System::Windows::Forms::AutoScaleMode::Font);
				this->getControls()->Add(this->label6);
				this->getControls()->Add(this->listBox1);
				this->getControls()->Add(this->chkShowAll);
				this->getControls()->Add(this->label5);
				this->getControls()->Add(this->label4);
				this->getControls()->Add(this->txtLat);
				this->getControls()->Add(this->txtLong);
				this->getControls()->Add(this->label3);
				this->getControls()->Add(this->label2);
				this->getControls()->Add(this->txtFind);
				this->getControls()->Add(this->label1);
				this->setName(L"GeoCoderControl");
				this->setSize(System::Drawing::Size(322, 283));
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
