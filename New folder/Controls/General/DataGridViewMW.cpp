#include "DataGridViewMW.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace General
		{
			using namespace MapWinGIS;

			DataGridViewMW::DataGridViewMW()
			{
				InitializeComponent();
			}

			void DataGridViewMW::InitializeComponent()
			{
				System::Windows::Forms::DataGridViewCellStyle *dataGridViewCellStyle1 = new System::Windows::Forms::DataGridViewCellStyle();
				(static_cast<System::ComponentModel::ISupportInitialize*>(this))->BeginInit();
				this->SuspendLayout();
				// 
				// DataGridViewMW
				// 
				this->setAllowUserToAddRows(false);
				this->setAllowUserToDeleteRows(false);
				this->setAllowUserToResizeRows(false);
				this->setBackgroundColor(System::Drawing::Color::White);
				dataGridViewCellStyle1->SelectionBackColor = System::Drawing::Color::White;
				dataGridViewCellStyle1->SelectionForeColor = System::Drawing::Color::Black;
				this->setRowsDefaultCellStyle(dataGridViewCellStyle1);
				this->setSelectionMode(System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect);
				this->CellFormatting += new System::Windows::Forms::DataGridViewCellFormattingEventHandler(this->DataGridViewMW_CellFormatting);
				this->RowsAdded += new System::Windows::Forms::DataGridViewRowsAddedEventHandler(this->DataGridViewMW_RowsAdded);
				this->CellPainting += new System::Windows::Forms::DataGridViewCellPaintingEventHandler(this->DataGridViewMW_CellPainting);
				this->CurrentCellChanged += new System::EventHandler(this->DataGridViewMW_CurrentCellChanged);
				this->RowsRemoved += new System::Windows::Forms::DataGridViewRowsRemovedEventHandler(this->DataGridViewMW_RowsRemoved);
				(static_cast<System::ComponentModel::ISupportInitialize*>(this))->EndInit();
				this->ResumeLayout(false);

			}

			void DataGridViewMW::DataGridViewMW_CellPainting(std::any sender, System::Windows::Forms::DataGridViewCellPaintingEventArgs *e)
			{
				if (this->getCurrentCell() == nullptr)
				{
					return;
				}
				if (e->ColumnIndex == this->getCurrentCell()->ColumnIndex && e->RowIndex == this->getCurrentCell()->RowIndex)
				{
					e->Paint(e->CellBounds, DataGridViewPaintParts::All);

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (Pen p = new Pen(Color.Black, 4))
					{
						Pen *p = new Pen(Color::Black, 4);
						Rectangle rect = e->CellBounds;
						rect.Width -= 1;
						rect.Height -= 1;
						ControlPaint::DrawFocusRectangle(e->Graphics, rect);
						delete p;
					}
					e->Handled = true;
				}
			}

			void DataGridViewMW::DataGridViewMW_CurrentCellChanged(std::any sender, EventArgs *e)
			{
				if (this->getCurrentCell() == nullptr)
				{
					return;
				}

				int index = this->getCurrentCell()->ColumnIndex;
				DataGridViewCheckBoxColumn *cmn = dynamic_cast<DataGridViewCheckBoxColumn*>(this->getColumns()[index]);
				if (cmn != nullptr)
				{
					if (this->getIsCurrentCellDirty())
					{
						this->CommitEdit(DataGridViewDataErrorContexts::Commit);
					}
				}
			}

			DrawingOptions *DataGridViewMW::get_ShapefileDrawingOptions(int rowIndex)
			{
				if (!this->CheckSynchronization())
				{
					return nullptr;
				}

				if (rowIndex >= 0 && rowIndex < m_shapeOptions.size())
				{
					return m_shapeOptions[rowIndex];
				}

				return nullptr;
			}

			bool DataGridViewMW::set_ShapefileDrawingOptions(int rowIndex, DrawingOptions *options)
			{
				if (!this->CheckSynchronization())
				{
					return false;
				}

				if (rowIndex >= 0 && rowIndex < m_shapeOptions.size())
				{
					if (options->Options != nullptr) // to avoid additional checks later
					{
						m_shapeOptions[rowIndex] = options;
						return true;
					}
				}

				return false;
			}

			bool DataGridViewMW::CheckSynchronization()
			{
				bool val = m_shapeOptions.size() == this->getRows()->Count;
				if (!val)
				{
					System::Diagnostics::Debug::Print(L"Broken syncronization inside custom data grid view");
				}
				return val;
			}

			int DataGridViewMW::getShapefileDrawingColumn() const
			{
				return m_shapeDrawingColumn;
			}

			void DataGridViewMW::setShapefileDrawingColumn(int value)
			{
				m_shapeDrawingColumn = value;
			}

			void DataGridViewMW::DataGridViewMW_RowsAdded(std::any sender, DataGridViewRowsAddedEventArgs *e)
			{
				for (int i = 0; i < e->RowCount; i++)
				{
					m_shapeOptions.Insert(e->RowIndex, nullptr);
				}
			}

			void DataGridViewMW::DataGridViewMW_RowsRemoved(std::any sender, DataGridViewRowsRemovedEventArgs *e)
			{
				for (int i = 0; i < e->RowCount; i++)
				{
					m_shapeOptions.erase(m_shapeOptions.begin() + e->RowIndex);
				}
			}

			void DataGridViewMW::DataGridViewMW_CellFormatting(std::any sender, DataGridViewCellFormattingEventArgs *e)
			{
				if (e->ColumnIndex != m_shapeDrawingColumn)
				{
					return;
				}

				if (!this->CheckSynchronization())
				{
					return;
				}

				System::Drawing::Image *img = dynamic_cast<System::Drawing::Image*>(e->Value);
				if (img != nullptr)
				{
					DrawingOptions *val = m_shapeOptions[e->RowIndex];
					if (val != nullptr && val->Options != nullptr)
					{
						Graphics *g = Graphics::FromImage(img);
						g->Clear(Color::White);
						g->InterpolationMode = InterpolationMode::HighQualityBicubic;
						g->SmoothingMode = SmoothingMode::HighQuality;

						unsigned int color = static_cast<unsigned int>(ColorTranslator::ToOle(this->getBackgroundColor()));

						std::any hdc = g->GetHdc();

						if (val->Type == ShpfileType::SHP_POLYGON)
						{
							val->Options->DrawRectangle(hdc, 0, 0, img->Width - 1, img->Height - 1, true, img->Width, img->Height, color);
						}
						else if (val->Type == ShpfileType::SHP_POLYLINE)
						{
							val->Options->DrawLine(hdc, 0, 0, img->Width - 1, img->Height - 1, true, img->Width, img->Height, color);
						}
						else if (val->Type == ShpfileType::SHP_POINT)
						{
							val->Options->DrawPoint(hdc, 0.0f, 0.0f, img->Width, img->Height, color);
						}

						g->ReleaseHdc(hdc);
						delete g;
					}
				}
			}

			DrawingOptions::DrawingOptions(ShapeDrawingOptions *options, ShpfileType *type)
			{
				Options = options;
				Type = type;
			}
		}
	}
}
