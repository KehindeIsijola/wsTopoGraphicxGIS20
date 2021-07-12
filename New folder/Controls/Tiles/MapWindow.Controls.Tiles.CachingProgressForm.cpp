#include "MapWindow.Controls.Tiles.CachingProgressForm.h"
#include "MapWindow.Controls.Tiles.PrefetcherForm.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{

#if defined(OCX_VERSION49)
			CachingProgressForm::CachingProgressForm(PrefetcherForm *parent)
			{
				InitializeComponent();
				this->Shown += new System::EventHandler(this->CachingProgressForm_Shown);
				this->parent = parent;
				if (parent == nullptr)
				{
					throw ArgumentNullException("Reference to the parent form wasn't passed");
				}
			}
#endif

#if defined(OCX_VERSION49)
			void CachingProgressForm::CachingProgressForm_Shown(std::any sender, EventArgs *e)
			{
				parent->MoveFirst();
				DoCaching();
			}
#endif

#if defined(OCX_VERSION49)
			void CachingProgressForm::DoCaching()
			{
				if (!parent->HasRow())
				{
					this->DialogResult = System::Windows::Forms::DialogResult::OK;
					return;
				}

				if (parent->RowChecked())
				{
					double xMin, xMax, yMin, yMax, zMin, zMax;
					parent->extents->GetBounds(xMin, yMin, zMin, xMax, yMax, zMax);
					int zoom = parent->GetRowZoom();
					this->Text = StringHelper::formatSimple(L"Caching: <zoom = {0}>", zoom);
					this->progressBar1->Maximum = parent->tiles->Prefetch(yMin, yMax, xMin, xMax, zoom, parent->getSelectedProvider(), this);
					if (this->progressBar1->Maximum == 0)
					{
						parent->MoveToNextRow();
						this->DoCaching();
					}
				}
				else
				{
					parent->MoveToNextRow();
					this->DoCaching();
				}
			}
#endif

			void CachingProgressForm::Error(const std::wstring &KeyOfSender, const std::wstring &ErrorMsg)
			{
				Debug::WriteLine(L"MapWinGIS error: " + ErrorMsg);
			}

			void CachingProgressForm::Progress(const std::wstring &KeyOfSender, int Percent, const std::wstring &Message)
			{
				if (this->InvokeRequired)
				{
					ProgressDelegate d = [&] (int Percent) {ShowStatus(Percent);};
					this->BeginInvoke(d, std::vector<std::any> {Percent});
				}
				else
				{
					ShowStatus(Percent);
				}
			}

			void CachingProgressForm::ShowStatus(int Percent)
			{
					#if defined(OCX_VERSION49)
				if (Percent == -1)
				{
					this->lblStatus->Text = L"Finished";
					parent->SetRowStatus(L"Ok");
					parent->MoveToNextRow();
					DoCaching();
				}
				else if (Percent == -2)
				{
					MessageBox::Show(L"Aborted by user");
					this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				}
				else
				{
					this->lblStatus->Text = L"Loaded: " + std::to_wstring(Percent);
					this->progressBar1->Value = std::min(Percent, this->progressBar1->Maximum);
					Application->DoEvents();
				}
					#endif
			}

			void CachingProgressForm::btnCancel_Click(std::any sender, EventArgs *e)
			{
				stopped = true;
			}

			bool CachingProgressForm::StopFunction()
			{
				return stopped;
			}

			void CachingProgressForm::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void CachingProgressForm::InitializeComponent()
			{
				this->progressBar1 = new System::Windows::Forms::ProgressBar();
				this->btnCancel = new System::Windows::Forms::Button();
				this->lblStatus = new System::Windows::Forms::Label();
				this->button1 = new System::Windows::Forms::Button();
				this->SuspendLayout();
				// 
				// progressBar1
				// 
				this->progressBar1->Location = System::Drawing::Point(12, 12);
				this->progressBar1->Name = L"progressBar1";
				this->progressBar1->Size = System::Drawing::Size(484, 19);
				this->progressBar1->TabIndex = 0;
				// 
				// btnCancel
				// 
				this->btnCancel->Location = System::Drawing::Point(415, 37);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = System::Drawing::Size(81, 25);
				this->btnCancel->TabIndex = 1;
				this->btnCancel->Text = L"Cancel";
				this->btnCancel->UseVisualStyleBackColor = true;
				this->btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
				// 
				// lblStatus
				// 
				this->lblStatus->AutoSize = true;
				this->lblStatus->Location = System::Drawing::Point(12, 37);
				this->lblStatus->Name = L"lblStatus";
				this->lblStatus->Size = System::Drawing::Size(0, 13);
				this->lblStatus->TabIndex = 2;
				// 
				// button1
				// 
				this->button1->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->button1->Location = System::Drawing::Point(415, 80);
				this->button1->Name = L"button1";
				this->button1->Size = System::Drawing::Size(81, 25);
				this->button1->TabIndex = 3;
				this->button1->Text = L"Cancel";
				this->button1->UseVisualStyleBackColor = true;
				// 
				// CachingProgressForm
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->button1;
				this->ClientSize = System::Drawing::Size(508, 70);
				this->Controls->Add(this->button1);
				this->Controls->Add(this->lblStatus);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->progressBar1);
				this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
				this->MaximizeBox = false;
				this->MinimizeBox = false;
				this->Name = L"CachingProgressForm";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Caching: <zoom = 8>";

				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
