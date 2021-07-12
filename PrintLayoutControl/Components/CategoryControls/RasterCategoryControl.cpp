#include "RasterCategoryControl.h"
#include "TabColorControl.h"
#include "../StatisticalBreaks/BreakSliderGraph.h"
#include "../mwProgressBar.h"
#include "../Angles/AngleControl.h"
#include "../DoubleBox.h"
#include "../StatisticalBreaks/BreakSliderEventArgs.h"
#include "../StatisticalBreaks/BreakSlider.h"
#include "ColorRangeEventArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		RasterCategoryControl::RasterCategoryControl()
		{

			InitializeComponent();
			Configure();
		}

		RasterCategoryControl::RasterCategoryControl(IRasterLayer ^layer)
		{
			InitializeComponent();
			Configure();
			Initialize(layer);
		}

		void RasterCategoryControl::OnMouseWheel(MouseEventArgs ^e)
		{
			Point ^screenLoc = PointToScreen(e->Location);
			Point ^bsPoint = breakSliderGraph1->PointToClient(screenLoc);
			if (breakSliderGraph1->ClientRectangle->Contains(bsPoint))
			{
				breakSliderGraph1->DoMouseWheel(e->Delta, bsPoint->X);
				return;
			}
			UserControl::OnMouseWheel(e);
		}

		void RasterCategoryControl::Configure()
		{
			dgvCategories->CellFormatting += dgvCategories_CellFormatting;
			dgvCategories->CellDoubleClick += dgvCategories_CellDoubleClick;
			dgvCategories->SelectionChanged += gcnew EventHandler(this, &RasterCategoryControl::dgvCategories_SelectionChanged);
			dgvCategories->CellValidated += gcnew DataGridViewCellEventHandler(this, &RasterCategoryControl::dgvCategories_CellValidated);
			dgvCategories->MouseDown += gcnew MouseEventHandler(this, &RasterCategoryControl::dgvCategories_MouseDown);
			cmbInterval->SelectedItem = "EqualInterval";
			breakSliderGraph1->SliderSelected += gcnew System::EventHandler<BreakSliderEventArgs^>(this, &RasterCategoryControl::breakSliderGraph1_SliderSelected);
			_quickSchemes = gcnew ContextMenu();
			array<String^> ^names = Enum::GetNames(ColorSchemes::typeid);
			for each (String ^name in names)
			{
				MenuItem ^mi = gcnew MenuItem(name, QuickSchemeClicked);
				_quickSchemes->MenuItems->Add(mi);
			}
			cmbIntervalSnapping->Items->Clear();
			auto result = Enum::GetValues(IntervalSnapMethods::typeid);
			for each (auto item in result)
			{
				cmbIntervalSnapping->Items->Add(item);
			}
			cmbIntervalSnapping->SelectedItem = IntervalSnapMethods::Rounding;
			_cleanupTimer = gcnew Timer();
			_cleanupTimer->Interval = 10;
			_cleanupTimer->Tick += gcnew EventHandler(this, &RasterCategoryControl::_cleanupTimer_Tick);

			// Allows shaded Relief to be edited
			_shadedReliefDialog = gcnew PropertyDialog();
			_shadedReliefDialog->ChangesApplied += PropertyDialog_ChangesApplied;

		}

		void RasterCategoryControl::dgvCategories_MouseDown(Object ^sender, MouseEventArgs ^e)
		{
			if (_ignoreEnter)
			{
				return;
			}
			_activeCategoryIndex = dgvCategories->HitTest(e->X, e->Y).RowIndex;
		}

		void RasterCategoryControl::_cleanupTimer_Tick(Object ^sender, EventArgs ^e)
		{
			// When a row validation causes rows above the edit row to be removed,
			// we can't easilly update the table during the validation event.
			// The timer allows the validation to finish before updating the table.
			_cleanupTimer->Stop();
			_ignoreValidation = true;
			UpdateTable();
			if (_activeCategoryIndex >= 0 && _activeCategoryIndex < dgvCategories->Rows->Count)
			{
				dgvCategories->Rows[_activeCategoryIndex]->Selected = true;
			}

			_ignoreValidation = false;
			_ignoreEnter = false;
		}

		void RasterCategoryControl::breakSliderGraph1_SliderSelected(Object ^sender, BreakSliderEventArgs ^e)
		{
			int index = breakSliderGraph1->Breaks->IndexOf(e->Slider);
			dgvCategories->Rows[index]->Selected = true;
		}

		void RasterCategoryControl::dgvCategories_CellValidated(Object ^sender, DataGridViewCellEventArgs ^e)
		{
			if (_ignoreValidation)
			{
				return;
			}
			if (e->ColumnIndex == 2)
			{
				IColorCategory ^fctxt = _newScheme->Categories[e->RowIndex];
				fctxt->LegendText = safe_cast<String^>(dgvCategories[e->ColumnIndex, e->RowIndex]->Value);
				return;
			}

			if (e->ColumnIndex != 1)
			{
				return;
			}

			BreakSlider ^b;
			IColorCategory ^cb = _newScheme->Categories[e->RowIndex];
			if (safe_cast<String^>(dgvCategories[e->ColumnIndex, e->RowIndex]->Value) == cb->LegendText)
			{
				return;
			}
			_ignoreEnter = true;
			String ^exp = safe_cast<String^>(dgvCategories[e->ColumnIndex, e->RowIndex]->Value);
			cb->LegendText = exp;

			cb->Range = gcnew Range(exp);
			if (cb->Range.Maximum != nullptr && cb->Range.Maximum > _raster->Maximum)
			{
				cb->Range->Maximum = _raster->Maximum;
			}
			if (cb->Range.Minimum != nullptr && cb->Range.Minimum > _raster->Maximum)
			{
				cb->Range->Minimum = _raster->Maximum;
			}
			if (cb->Range.Maximum != nullptr && cb->Range.Minimum < _raster->Minimum)
			{
				cb->Range->Minimum = _raster->Minimum;
			}
			if (cb->Range.Minimum != nullptr && cb->Range.Minimum < _raster->Minimum)
			{
				cb->Range->Minimum = _raster->Minimum;
			}
			cb->ApplyMinMax(_newScheme->EditorSettings);
			ColorCategoryCollection ^breaks = _newScheme->Categories;
			breaks->SuspendEvents();
			if (cb->Range->Minimum == nullptr && cb->Range->Maximum == nullptr)
			{
				breaks->Clear();
				breaks->Add(cb);
			}
			else if (cb->Range->Maximum == nullptr)
			{
				List<IColorCategory^> ^removeList = gcnew List<IColorCategory^>();

				int iPrev = e->RowIndex - 1;
				for (int i = 0; i < e->RowIndex; i++)
				{
					 // If the specified max is below the minima of a lower range, remove the lower range.
					if (breaks[i].Minimum > cb->Minimum)
					{
						removeList->Add(breaks[i]);
						iPrev--;
					}
					else if (breaks[i].Maximum > cb->Minimum || i == iPrev)
					{
						// otherwise, if the maximum of a lower range is higher than the value, adjust it.
						breaks[i]->Maximum = cb->Minimum;
						breaks[i].ApplyMinMax(_symbolizer->EditorSettings);
					}
				}
				for (int i = e->RowIndex + 1; i < breaks->Count(); i++)
				{
					// Since we have just assigned an absolute maximum, any previous categories
					// that fell above the edited category should be removed.
					removeList->Add(breaks[i]);
				}
				for each (IColorCategory ^brk in removeList)
				{
					// Do the actual removal.
					breaks->Remove(brk);
				}
			}
			else if (cb->Range->Minimum == nullptr)
			{
				List<IColorCategory^> ^removeList = gcnew List<IColorCategory^>();

				int iNext = e->RowIndex + 1;
				for (int i = e->RowIndex + 1; i < breaks->Count; i++)
				{
					// If the specified max is below the minima of a lower range, remove the lower range.
					if (breaks[i].Maximum < cb->Maximum)
					{
						removeList->Add(breaks[i]);
						iNext++;
					}
					else if (breaks[i].Minimum < cb->Maximum || i == iNext)
					{
						// otherwise, if the maximum of a lower range is higher than the value, adjust it.
						breaks[i]->Minimum = cb->Maximum;
						breaks[i].ApplyMinMax(_symbolizer->EditorSettings);

					}
				}
				for (int i = 0; i < e->RowIndex; i++)
				{
					// Since we have just assigned an absolute minimum, any previous categories
					// that fell above the edited category should be removed.
					removeList->Add(breaks[i]);
				}

				for each (IColorCategory ^brk in removeList)
				{
					// Do the actual removal.
					breaks->Remove(brk);
				}
			}
			else
			{
			   // We have two values.  Adjust any above or below that conflict.
				List<IColorCategory^> ^removeList = gcnew List<IColorCategory^>();
				int iPrev = e->RowIndex - 1;
				for (int i = 0; i < e->RowIndex; i++)
				{
					// If the specified max is below the minima of a lower range, remove the lower range.
					if (breaks[i].Minimum > cb->Minimum)
					{
						removeList->Add(breaks[i]);
						iPrev--;
					}
					else if (breaks[i].Maximum > cb->Minimum || i == iPrev)
					{
						// otherwise, if the maximum of a lower range is higher than the value, adjust it.
						breaks[i]->Maximum = cb->Minimum;
						breaks[i].ApplyMinMax(_symbolizer->EditorSettings);
					}
				}
				int iNext = e->RowIndex + 1;
				for (int i = e->RowIndex + 1; i < breaks->Count; i++)
				{
					// If the specified max is below the minima of a lower range, remove the lower range.
					if (breaks[i].Maximum < cb->Maximum)
					{
						removeList->Add(breaks[i]);
						iNext++;
					}
					else if (breaks[i].Minimum < cb->Maximum || i == iNext)
					{
						// otherwise, if the maximum of a lower range is higher than the value, adjust it.
						breaks[i]->Minimum = cb->Maximum;
						breaks[i].ApplyMinMax(_symbolizer->EditorSettings);
					}
				}
				for each (IColorCategory ^brk in removeList)
				{
					// Do the actual removal.
					breaks->Remove(brk);
				}


			}
			breaks->ResumeEvents();
			_ignoreRefresh = true;
			cmbInterval->SelectedItem = IntervalMethods::Manual.ToString();
			_symbolizer->EditorSettings->IntervalMethod = IntervalMethods::Manual;
			_ignoreRefresh = false;
			UpdateStatistics(false);
			_cleanupTimer->Start();


		}

		void RasterCategoryControl::dgvCategories_SelectionChanged(Object ^sender, EventArgs ^e)
		{
			if (breakSliderGraph1 == nullptr)
			{
				return;
			}
			if (breakSliderGraph1->Breaks == nullptr)
			{
				return;
			}
			if (dgvCategories->SelectedRows->Count > 0)
			{
				int index = dgvCategories->Rows->IndexOf(dgvCategories->SelectedRows[0]);
				if (breakSliderGraph1->Breaks->Count == 0 || index >= breakSliderGraph1->Breaks->Count)
				{
					return;
				}
				breakSliderGraph1->SelectBreak(breakSliderGraph1->Breaks[index]);
			}
			else
			{
				breakSliderGraph1->SelectBreak(nullptr);
			}
			breakSliderGraph1->Invalidate();
		}

		void RasterCategoryControl::Initialize(IRasterLayer ^layer)
		{
			_originalLayer = layer;
			_newLayer = layer->Copy();
			_symbolizer = layer->Symbolizer;
			_newScheme = _symbolizer->Scheme;
			_raster = layer->DataSet;
			GetSettings();

		}

		void RasterCategoryControl::UpdateTable()
		{
			dgvCategories->SuspendLayout();
			dgvCategories->Rows->Clear();

			ColorCategoryCollection ^breaks = _newScheme->Categories;
			int i = 0;
			if (breaks->Count > 0)
			{
				dgvCategories->Rows->Add(breaks->Count);
				for each (IColorCategory ^brk in breaks)
				{

					dgvCategories[1, i]->Value = brk->Range.ToString(_symbolizer->EditorSettings.IntervalSnapMethod, _symbolizer->EditorSettings.IntervalRoundingDigits);
					dgvCategories[2, i]->Value = brk->LegendText;
					i++;
				}
			}
			dgvCategories->ResumeLayout();
			dgvCategories->Invalidate();
		}

		double RasterCategoryControl::Maximum::get()
		{
			return _maximum;
		}

		void RasterCategoryControl::Maximum::set(double value)
		{
			_maximum = value;
		}

		double RasterCategoryControl::Minimum::get()
		{
			return _minimum;
		}

		void RasterCategoryControl::Minimum::set(double value)
		{
			_minimum = value;
		}

		void RasterCategoryControl::ApplyChanges()
		{
			OnApplyChanges();
		}

		void RasterCategoryControl::OnApplyChanges()
		{

			// SetSettings(); When applying a scheme settings are set, so don't bother here.
			_originalLayer->Symbolizer = _newLayer->Symbolizer.Copy();
			//_originalLayer.Symbolizer.Scheme.Categories.UpdateItemParentPointers();
			if (_originalLayer->Symbolizer.ShadedRelief.IsUsed)
			{
				if (_originalLayer->Symbolizer.ShadedRelief.HasChanged || _originalLayer->Symbolizer->HillShade == nullptr)
				{
					_originalLayer->Symbolizer.CreateHillShade(mwProgressBar1);
				}
			}
			_originalLayer->WriteBitmap(mwProgressBar1);
			ChangesApplied(_originalLayer, gcnew EventArgs());
		}

		void RasterCategoryControl::RefreshValues()
		{
			if (_ignoreRefresh)
			{
				return;
			}
			SetSettings();
			_newScheme->CreateCategories(_raster);
			UpdateTable();
			UpdateStatistics(true); // if the parameter is true, even on manual, the breaks are reset.
			breakSliderGraph1->Invalidate();
		}

		void RasterCategoryControl::dgvCategories_CellDoubleClick(Object ^sender, DataGridViewCellEventArgs ^e)
		{
			int count = _newScheme->Categories->Count;
			if (e->ColumnIndex == 0 && e->RowIndex < count)
			{
				_dblClickEditIndex = e->RowIndex;
				_tabColorDialog = gcnew TabColorDialog();
				_tabColorDialog->ChangesApplied += gcnew EventHandler(this, &RasterCategoryControl::_tabColorDialog_ChangesApplied);
				_tabColorDialog->StartColor = _newScheme->Categories[_dblClickEditIndex].LowColor;
				_tabColorDialog->EndColor = _newScheme->Categories[_dblClickEditIndex].HighColor;
				_tabColorDialog->Show(ParentForm);
			}
		}

		void RasterCategoryControl::_tabColorDialog_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			if (_newScheme == nullptr)
			{
				return;
			}
			if (_newScheme->Categories == nullptr)
			{
				return;
			}
			if (_dblClickEditIndex < 0 || _dblClickEditIndex > _newScheme->Categories->Count)
			{
				return;
			}
			_newScheme->Categories[_dblClickEditIndex]->LowColor = _tabColorDialog->StartColor;
			_newScheme->Categories[_dblClickEditIndex]->HighColor = _tabColorDialog->EndColor;
			UpdateTable();
		}

		void RasterCategoryControl::dgvCategories_CellFormatting(Object ^sender, DataGridViewCellFormattingEventArgs ^e)
		{
			if (_newScheme == nullptr)
			{
				return;
			}
			int count = _newScheme->Categories->Count;
			if (count == 0)
			{
				return;
			}

			// Replace string values in the column with images.
			if (e->ColumnIndex != 0)
			{
				return;
			}
			Image ^img = dynamic_cast<Image^>(e->Value);
			if (img == nullptr)
			{
				return;
			}
			Graphics ^g = Graphics::FromImage(img);
			g->Clear(Color::White);

			if (count > e->RowIndex)
			{

				Rectangle ^rect = gcnew Rectangle(0, 0, img->Width, img->Height);
				_newScheme->DrawCategory(e->RowIndex, g, rect);

			}
			delete g;
		}

		void RasterCategoryControl::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(RasterCategoryControl::typeid);
			System::Windows::Forms::DataGridViewCellStyle ^dataGridViewCellStyle1 = gcnew System::Windows::Forms::DataGridViewCellStyle();
			System::Windows::Forms::DataGridViewCellStyle ^dataGridViewCellStyle2 = gcnew System::Windows::Forms::DataGridViewCellStyle();
			this->ttHelp = gcnew System::Windows::Forms::ToolTip(this->components);
			this->btnRamp = gcnew System::Windows::Forms::Button();
			this->cmdRefresh = gcnew System::Windows::Forms::Button();
			this->btnQuick = gcnew System::Windows::Forms::Button();
			this->dataGridViewImageColumn1 = gcnew System::Windows::Forms::DataGridViewImageColumn();
			this->btnAdd = gcnew System::Windows::Forms::Button();
			this->btnDelete = gcnew System::Windows::Forms::Button();
			this->tabScheme = gcnew System::Windows::Forms::TabControl();
			this->tabStatistics = gcnew System::Windows::Forms::TabPage();
			this->nudSigFig = gcnew System::Windows::Forms::NumericUpDown();
			this->lblSigFig = gcnew System::Windows::Forms::Label();
			this->label1 = gcnew System::Windows::Forms::Label();
			this->cmbIntervalSnapping = gcnew System::Windows::Forms::ComboBox();
			this->dgvStatistics = gcnew System::Windows::Forms::DataGridView();
			this->Stat = gcnew System::Windows::Forms::DataGridViewTextBoxColumn();
			this->Value = gcnew System::Windows::Forms::DataGridViewTextBoxColumn();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->cmbInterval = gcnew System::Windows::Forms::ComboBox();
			this->nudCategoryCount = gcnew System::Windows::Forms::NumericUpDown();
			this->lblBreaks = gcnew System::Windows::Forms::Label();
			this->tabGraph = gcnew System::Windows::Forms::TabPage();
			this->lblColumns = gcnew System::Windows::Forms::Label();
			this->nudColumns = gcnew System::Windows::Forms::NumericUpDown();
			this->chkLog = gcnew System::Windows::Forms::CheckBox();
			this->chkShowStd = gcnew System::Windows::Forms::CheckBox();
			this->chkShowMean = gcnew System::Windows::Forms::CheckBox();
			this->breakSliderGraph1 = gcnew TopoGraphicxGIS::Components::BreakSliderGraph();
			this->dgvCategories = gcnew System::Windows::Forms::DataGridView();
			this->colSymbol = gcnew System::Windows::Forms::DataGridViewImageColumn();
			this->colValues = gcnew System::Windows::Forms::DataGridViewTextBoxColumn();
			this->colLegendText = gcnew System::Windows::Forms::DataGridViewTextBoxColumn();
			this->colCount = gcnew System::Windows::Forms::DataGridViewTextBoxColumn();
			this->chkHillshade = gcnew System::Windows::Forms::CheckBox();
			this->btnShadedRelief = gcnew System::Windows::Forms::Button();
			this->groupBox1 = gcnew System::Windows::Forms::GroupBox();
			this->dbxElevationFactor = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->angLightDirection = gcnew TopoGraphicxGIS::Components::AngleControl();
			this->mwProgressBar1 = gcnew TopoGraphicxGIS::Components::mwProgressBar();
			this->tccColorRange = gcnew TopoGraphicxGIS::Components::TabColorControl();
			this->tabScheme->SuspendLayout();
			this->tabStatistics->SuspendLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudSigFig))->BeginInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStatistics))->BeginInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudCategoryCount))->BeginInit();
			this->tabGraph->SuspendLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudColumns))->BeginInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCategories))->BeginInit();
			this->groupBox1->SuspendLayout();
			this->SuspendLayout();
			// 
			// btnRamp
			// 
			this->btnRamp->Image = (safe_cast<System::Drawing::Image^>(resources->GetObject("btnRamp.Image")));
			this->btnRamp->Location = gcnew System::Drawing::Point(691, 3);
			this->btnRamp->Name = "btnRamp";
			this->btnRamp->Size = gcnew System::Drawing::Size(60, 40);
			this->btnRamp->TabIndex = 4;
			this->ttHelp->SetToolTip(this->btnRamp, "Builds a sequential ramp of colors instead of random colors");
			this->btnRamp->UseVisualStyleBackColor = true;
			this->btnRamp->Click += gcnew System::EventHandler(this, &RasterCategoryControl::btnRamp_Click);
			// 
			// cmdRefresh
			// 
			this->cmdRefresh->Image = (safe_cast<System::Drawing::Image^>(resources->GetObject("cmdRefresh.Image")));
			this->cmdRefresh->Location = gcnew System::Drawing::Point(629, 3);
			this->cmdRefresh->Name = "cmdRefresh";
			this->cmdRefresh->Size = gcnew System::Drawing::Size(56, 40);
			this->cmdRefresh->TabIndex = 3;
			this->ttHelp->SetToolTip(this->cmdRefresh, "Regenerates all the colors randomly, using the same original categories.");
			this->cmdRefresh->UseVisualStyleBackColor = true;
			this->cmdRefresh->Click += gcnew System::EventHandler(this, &RasterCategoryControl::cmdRefresh_Click);
			// 
			// btnQuick
			// 
			this->btnQuick->Image = (safe_cast<System::Drawing::Image^>(resources->GetObject("btnQuick.Image")));
			this->btnQuick->Location = gcnew System::Drawing::Point(591, 20);
			this->btnQuick->Name = "btnQuick";
			this->btnQuick->Size = gcnew System::Drawing::Size(32, 23);
			this->btnQuick->TabIndex = 19;
			this->ttHelp->SetToolTip(this->btnQuick, "Choose from some predefined raster symbologies.");
			this->btnQuick->UseVisualStyleBackColor = true;
			this->btnQuick->Click += gcnew System::EventHandler(this, &RasterCategoryControl::btnQuick_Click);
			// 
			// dataGridViewImageColumn1
			// 
			this->dataGridViewImageColumn1->FillWeight = 76.14214F;
			this->dataGridViewImageColumn1->HeaderText = "Symbol";
			this->dataGridViewImageColumn1->Image = TopoGraphicxGIS::Images::info;
			this->dataGridViewImageColumn1->Name = "dataGridViewImageColumn1";
			this->dataGridViewImageColumn1->Resizable = System::Windows::Forms::DataGridViewTriState::True;
			this->dataGridViewImageColumn1->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::Automatic;
			this->dataGridViewImageColumn1->Width = 66;
			// 
			// btnAdd
			// 
			this->btnAdd->Image = TopoGraphicxGIS::Images::add;
			this->btnAdd->Location = gcnew System::Drawing::Point(511, 20);
			this->btnAdd->Name = "btnAdd";
			this->btnAdd->Size = gcnew System::Drawing::Size(34, 23);
			this->btnAdd->TabIndex = 15;
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &RasterCategoryControl::btnAdd_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Image = TopoGraphicxGIS::Images::delete_Renamed;
			this->btnDelete->Location = gcnew System::Drawing::Point(551, 20);
			this->btnDelete->Name = "btnDelete";
			this->btnDelete->Size = gcnew System::Drawing::Size(34, 23);
			this->btnDelete->TabIndex = 16;
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &RasterCategoryControl::btnDelete_Click);
			// 
			// tabScheme
			// 
			this->tabScheme->Controls->Add(this->tabStatistics);
			this->tabScheme->Controls->Add(this->tabGraph);
			this->tabScheme->Location = gcnew System::Drawing::Point(260, 272);
			this->tabScheme->Name = "tabScheme";
			this->tabScheme->SelectedIndex = 0;
			this->tabScheme->Size = gcnew System::Drawing::Size(494, 239);
			this->tabScheme->TabIndex = 14;
			// 
			// tabStatistics
			// 
			this->tabStatistics->Controls->Add(this->nudSigFig);
			this->tabStatistics->Controls->Add(this->lblSigFig);
			this->tabStatistics->Controls->Add(this->label1);
			this->tabStatistics->Controls->Add(this->cmbIntervalSnapping);
			this->tabStatistics->Controls->Add(this->dgvStatistics);
			this->tabStatistics->Controls->Add(this->label2);
			this->tabStatistics->Controls->Add(this->cmbInterval);
			this->tabStatistics->Controls->Add(this->nudCategoryCount);
			this->tabStatistics->Controls->Add(this->lblBreaks);
			this->tabStatistics->Location = gcnew System::Drawing::Point(4, 22);
			this->tabStatistics->Name = "tabStatistics";
			this->tabStatistics->Padding = gcnew System::Windows::Forms::Padding(3);
			this->tabStatistics->Size = gcnew System::Drawing::Size(486, 213);
			this->tabStatistics->TabIndex = 1;
			this->tabStatistics->Text = "Statistics";
			this->tabStatistics->UseVisualStyleBackColor = true;
			// 
			// nudSigFig
			// 
			this->nudSigFig->Location = gcnew System::Drawing::Point(109, 87);
			this->nudSigFig->Maximum = System::Decimal(gcnew array<int>(4) {16, 0, 0, 0});
			this->nudSigFig->Name = "nudSigFig";
			this->nudSigFig->Size = gcnew System::Drawing::Size(51, 20);
			this->nudSigFig->TabIndex = 18;
			this->nudSigFig->ValueChanged += gcnew System::EventHandler(this, &RasterCategoryControl::nudSigFig_ValueChanged);
			// 
			// lblSigFig
			// 
			this->lblSigFig->AutoSize = true;
			this->lblSigFig->Location = gcnew System::Drawing::Point(2, 87);
			this->lblSigFig->Name = "lblSigFig";
			this->lblSigFig->Size = gcnew System::Drawing::Size(85, 13);
			this->lblSigFig->TabIndex = 17;
			this->lblSigFig->Text = "Rounding Digits:";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = gcnew System::Drawing::Point(14, 50);
			this->label1->Name = "label1";
			this->label1->Size = gcnew System::Drawing::Size(73, 13);
			this->label1->TabIndex = 16;
			this->label1->Text = "Interval Snap:";
			// 
			// cmbIntervalSnapping
			// 
			this->cmbIntervalSnapping->FormattingEnabled = true;
			this->cmbIntervalSnapping->Location = gcnew System::Drawing::Point(109, 47);
			this->cmbIntervalSnapping->Name = "cmbIntervalSnapping";
			this->cmbIntervalSnapping->Size = gcnew System::Drawing::Size(121, 21);
			this->cmbIntervalSnapping->TabIndex = 15;
			this->cmbIntervalSnapping->SelectedIndexChanged += gcnew System::EventHandler(this, &RasterCategoryControl::cmbIntervalSnapping_SelectedIndexChanged);
			// 
			// dgvStatistics
			// 
			this->dgvStatistics->AllowUserToAddRows = false;
			this->dgvStatistics->AllowUserToDeleteRows = false;
			dataGridViewCellStyle1->BackColor = System::Drawing::Color::AntiqueWhite;
			this->dgvStatistics->AlternatingRowsDefaultCellStyle = dataGridViewCellStyle1;
			dataGridViewCellStyle2->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleRight;
			dataGridViewCellStyle2->BackColor = System::Drawing::SystemColors::Control;
			dataGridViewCellStyle2->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			dataGridViewCellStyle2->ForeColor = System::Drawing::SystemColors::WindowText;
			dataGridViewCellStyle2->SelectionBackColor = System::Drawing::SystemColors::Highlight;
			dataGridViewCellStyle2->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
			dataGridViewCellStyle2->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
			this->dgvStatistics->ColumnHeadersDefaultCellStyle = dataGridViewCellStyle2;
			this->dgvStatistics->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvStatistics->ColumnHeadersVisible = false;
			this->dgvStatistics->Columns->AddRange(gcnew array<System::Windows::Forms::DataGridViewColumn^>(2) {this->Stat, this->Value});
			this->dgvStatistics->Location = gcnew System::Drawing::Point(257, 10);
			this->dgvStatistics->Name = "dgvStatistics";
			this->dgvStatistics->RowHeadersVisible = false;
			this->dgvStatistics->ShowCellErrors = false;
			this->dgvStatistics->Size = gcnew System::Drawing::Size(182, 158);
			this->dgvStatistics->TabIndex = 12;
			// 
			// Stat
			// 
			this->Stat->HeaderText = "Statistic";
			this->Stat->Name = "Stat";
			this->Stat->Width = 50;
			// 
			// Value
			// 
			this->Value->AutoSizeMode = System::Windows::Forms::DataGridViewAutoSizeColumnMode::Fill;
			this->Value->HeaderText = "Value";
			this->Value->Name = "Value";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = gcnew System::Drawing::Point(6, 10);
			this->label2->Name = "label2";
			this->label2->Size = gcnew System::Drawing::Size(84, 13);
			this->label2->TabIndex = 11;
			this->label2->Text = "Interval Method:";
			// 
			// cmbInterval
			// 
			this->cmbInterval->FormattingEnabled = true;
			this->cmbInterval->Items->AddRange(gcnew array<System::Object^>(3) {"EqualInterval", "Manual", "Quantile"});
			this->cmbInterval->Location = gcnew System::Drawing::Point(109, 10);
			this->cmbInterval->Name = "cmbInterval";
			this->cmbInterval->Size = gcnew System::Drawing::Size(121, 21);
			this->cmbInterval->TabIndex = 10;
			this->cmbInterval->SelectedIndexChanged += gcnew System::EventHandler(this, &RasterCategoryControl::cmbInterval_SelectedIndexChanged);
			// 
			// nudCategoryCount
			// 
			this->nudCategoryCount->Location = gcnew System::Drawing::Point(109, 125);
			this->nudCategoryCount->Name = "nudCategoryCount";
			this->nudCategoryCount->Size = gcnew System::Drawing::Size(45, 20);
			this->nudCategoryCount->TabIndex = 6;
			this->nudCategoryCount->Value = System::Decimal(gcnew array<int>(4) {5, 0, 0, 0});
			this->nudCategoryCount->ValueChanged += gcnew System::EventHandler(this, &RasterCategoryControl::nudCategoryCount_ValueChanged);
			// 
			// lblBreaks
			// 
			this->lblBreaks->AutoSize = true;
			this->lblBreaks->Location = gcnew System::Drawing::Point(14, 125);
			this->lblBreaks->Name = "lblBreaks";
			this->lblBreaks->Size = gcnew System::Drawing::Size(68, 13);
			this->lblBreaks->TabIndex = 2;
			this->lblBreaks->Text = "Num Breaks:";
			// 
			// tabGraph
			// 
			this->tabGraph->Controls->Add(this->lblColumns);
			this->tabGraph->Controls->Add(this->nudColumns);
			this->tabGraph->Controls->Add(this->chkLog);
			this->tabGraph->Controls->Add(this->chkShowStd);
			this->tabGraph->Controls->Add(this->chkShowMean);
			this->tabGraph->Controls->Add(this->breakSliderGraph1);
			this->tabGraph->Location = gcnew System::Drawing::Point(4, 22);
			this->tabGraph->Name = "tabGraph";
			this->tabGraph->Size = gcnew System::Drawing::Size(486, 213);
			this->tabGraph->TabIndex = 2;
			this->tabGraph->Text = "Graph";
			this->tabGraph->UseVisualStyleBackColor = true;
			// 
			// lblColumns
			// 
			this->lblColumns->AutoSize = true;
			this->lblColumns->Location = gcnew System::Drawing::Point(6, 194);
			this->lblColumns->Name = "lblColumns";
			this->lblColumns->Size = gcnew System::Drawing::Size(50, 13);
			this->lblColumns->TabIndex = 16;
			this->lblColumns->Text = "Columns:";
			// 
			// nudColumns
			// 
			this->nudColumns->Increment = System::Decimal(gcnew array<int>(4) {10, 0, 0, 0});
			this->nudColumns->Location = gcnew System::Drawing::Point(71, 191);
			this->nudColumns->Maximum = System::Decimal(gcnew array<int>(4) {1000, 0, 0, 0});
			this->nudColumns->Minimum = System::Decimal(gcnew array<int>(4) {10, 0, 0, 0});
			this->nudColumns->Name = "nudColumns";
			this->nudColumns->Size = gcnew System::Drawing::Size(52, 20);
			this->nudColumns->TabIndex = 15;
			this->nudColumns->Value = System::Decimal(gcnew array<int>(4) {40, 0, 0, 0});
			this->nudColumns->ValueChanged += gcnew System::EventHandler(this, &RasterCategoryControl::nudColumns_ValueChanged);
			// 
			// chkLog
			// 
			this->chkLog->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
			this->chkLog->AutoSize = true;
			this->chkLog->Location = gcnew System::Drawing::Point(267, 193);
			this->chkLog->Name = "chkLog";
			this->chkLog->Size = gcnew System::Drawing::Size(74, 17);
			this->chkLog->TabIndex = 13;
			this->chkLog->Text = "Log Scale";
			this->chkLog->UseVisualStyleBackColor = true;
			this->chkLog->CheckedChanged += gcnew System::EventHandler(this, &RasterCategoryControl::chkLog_CheckedChanged);
			// 
			// chkShowStd
			// 
			this->chkShowStd->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
			this->chkShowStd->AutoSize = true;
			this->chkShowStd->Location = gcnew System::Drawing::Point(139, 193);
			this->chkShowStd->Name = "chkShowStd";
			this->chkShowStd->Size = gcnew System::Drawing::Size(101, 17);
			this->chkShowStd->TabIndex = 12;
			this->chkShowStd->Text = "Show Std. Dev.";
			this->chkShowStd->UseVisualStyleBackColor = true;
			this->chkShowStd->CheckedChanged += gcnew System::EventHandler(this, &RasterCategoryControl::chkShowStd_CheckedChanged);
			// 
			// chkShowMean
			// 
			this->chkShowMean->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
			this->chkShowMean->AutoSize = true;
			this->chkShowMean->Location = gcnew System::Drawing::Point(397, 193);
			this->chkShowMean->Name = "chkShowMean";
			this->chkShowMean->Size = gcnew System::Drawing::Size(83, 17);
			this->chkShowMean->TabIndex = 11;
			this->chkShowMean->Text = "Show Mean";
			this->chkShowMean->UseVisualStyleBackColor = true;
			this->chkShowMean->CheckedChanged += gcnew System::EventHandler(this, &RasterCategoryControl::chkShowMean_CheckedChanged);
			// 
			// breakSliderGraph1
			// 
			this->breakSliderGraph1->BackColor = System::Drawing::Color::White;
			this->breakSliderGraph1->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->breakSliderGraph1->BreakColor = System::Drawing::Color::Blue;
			this->breakSliderGraph1->BreakSelectedColor = System::Drawing::Color::Red;
			this->breakSliderGraph1->FontColor = System::Drawing::Color::Black;
			this->breakSliderGraph1->IntervalMethod = TopoGraphicxGIS::Drawing::IntervalMethods::EqualInterval;
			this->breakSliderGraph1->Location = gcnew System::Drawing::Point(9, 3);
			this->breakSliderGraph1->LogY = false;
			this->breakSliderGraph1->MaximumSampleSize = 10000;
			this->breakSliderGraph1->MinHeight = 20;
			this->breakSliderGraph1->Name = "breakSliderGraph1";
			this->breakSliderGraph1->NumColumns = 40;
			this->breakSliderGraph1->RasterLayer = nullptr;
			this->breakSliderGraph1->Scheme = nullptr;
			this->breakSliderGraph1->ShowMean = false;
			this->breakSliderGraph1->ShowStandardDeviation = false;
			this->breakSliderGraph1->Size = gcnew System::Drawing::Size(471, 180);
			this->breakSliderGraph1->TabIndex = 10;
			this->breakSliderGraph1->Text = "breakSliderGraph1";
			this->breakSliderGraph1->Title = "Statistical Breaks:";
			this->breakSliderGraph1->TitleColor = System::Drawing::Color::Black;
			this->breakSliderGraph1->TitleFont = gcnew System::Drawing::Font("Arial", 20.0F, System::Drawing::FontStyle::Bold);
			this->breakSliderGraph1->SliderMoved += gcnew System::EventHandler<BreakSliderEventArgs^>(this, &RasterCategoryControl::breakSliderGraph1_SliderMoved);
			// 
			// dgvCategories
			// 
			this->dgvCategories->AllowUserToAddRows = false;
			this->dgvCategories->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvCategories->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvCategories->Columns->AddRange(gcnew array<System::Windows::Forms::DataGridViewColumn^>(4) {this->colSymbol, this->colValues, this->colLegendText, this->colCount});
			this->dgvCategories->Location = gcnew System::Drawing::Point(260, 49);
			this->dgvCategories->MultiSelect = false;
			this->dgvCategories->Name = "dgvCategories";
			this->dgvCategories->RowHeadersVisible = false;
			this->dgvCategories->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvCategories->Size = gcnew System::Drawing::Size(491, 217);
			this->dgvCategories->TabIndex = 13;
			// 
			// colSymbol
			// 
			this->colSymbol->FillWeight = 49.97129F;
			this->colSymbol->HeaderText = "Symbol";
			this->colSymbol->Image = TopoGraphicxGIS::Images::info;
			this->colSymbol->Name = "colSymbol";
			this->colSymbol->Resizable = System::Windows::Forms::DataGridViewTriState::True;
			// 
			// colValues
			// 
			this->colValues->FillWeight = 142.132F;
			this->colValues->HeaderText = "Values";
			this->colValues->Name = "colValues";
			this->colValues->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
			// 
			// colLegendText
			// 
			this->colLegendText->FillWeight = 157.008F;
			this->colLegendText->HeaderText = "Legend Text";
			this->colLegendText->Name = "colLegendText";
			// 
			// colCount
			// 
			this->colCount->FillWeight = 50.88878F;
			this->colCount->HeaderText = "Count";
			this->colCount->Name = "colCount";
			this->colCount->ReadOnly = true;
			this->colCount->SortMode = System::Windows::Forms::DataGridViewColumnSortMode::NotSortable;
			// 
			// chkHillshade
			// 
			this->chkHillshade->AutoSize = true;
			this->chkHillshade->Location = gcnew System::Drawing::Point(6, 0);
			this->chkHillshade->Name = "chkHillshade";
			this->chkHillshade->Size = gcnew System::Drawing::Size(69, 17);
			this->chkHillshade->TabIndex = 20;
			this->chkHillshade->Text = "Hillshade";
			this->chkHillshade->UseVisualStyleBackColor = true;
			this->chkHillshade->CheckedChanged += gcnew System::EventHandler(this, &RasterCategoryControl::chkHillshade_CheckedChanged);
			// 
			// btnShadedRelief
			// 
			this->btnShadedRelief->Location = gcnew System::Drawing::Point(153, 25);
			this->btnShadedRelief->Name = "btnShadedRelief";
			this->btnShadedRelief->Size = gcnew System::Drawing::Size(53, 31);
			this->btnShadedRelief->TabIndex = 21;
			this->btnShadedRelief->Text = "Details";
			this->btnShadedRelief->UseVisualStyleBackColor = true;
			this->btnShadedRelief->Click += gcnew System::EventHandler(this, &RasterCategoryControl::btnShadedRelief_Click);
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->dbxElevationFactor);
			this->groupBox1->Controls->Add(this->angLightDirection);
			this->groupBox1->Controls->Add(this->chkHillshade);
			this->groupBox1->Controls->Add(this->btnShadedRelief);
			this->groupBox1->Location = gcnew System::Drawing::Point(25, 289);
			this->groupBox1->Name = "groupBox1";
			this->groupBox1->Size = gcnew System::Drawing::Size(226, 173);
			this->groupBox1->TabIndex = 23;
			this->groupBox1->TabStop = false;
			// 
			// dbxElevationFactor
			// 
			this->dbxElevationFactor->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbxElevationFactor->BackColorRegular = System::Drawing::Color::Empty;
			this->dbxElevationFactor->Caption = "Elevation Factor";
			this->dbxElevationFactor->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbxElevationFactor->IsValid = true;
			this->dbxElevationFactor->Location = gcnew System::Drawing::Point(6, 130);
			this->dbxElevationFactor->Name = "dbxElevationFactor";
			this->dbxElevationFactor->NumberFormat = "E7";
			this->dbxElevationFactor->RegularHelp = "The Elevation Factor is a constant multiplier that converts the elevation unit (e" +
				"g. feet) into the projection units (eg. decimal degrees).";
			this->dbxElevationFactor->Size = gcnew System::Drawing::Size(212, 32);
			this->dbxElevationFactor->TabIndex = 24;
			this->dbxElevationFactor->Value = 0;
			this->dbxElevationFactor->TextChanged += gcnew System::EventHandler(this, &RasterCategoryControl::dbxElevationFactor_TextChanged);
			// 
			// angLightDirection
			// 
			this->angLightDirection->Angle = 45;
			this->angLightDirection->BackColor = System::Drawing::SystemColors::Control;
			this->angLightDirection->Caption = "Light Direction:";
			this->angLightDirection->Clockwise = true;
			this->angLightDirection->KnobColor = System::Drawing::Color::Green;
			this->angLightDirection->Location = gcnew System::Drawing::Point(6, 62);
			this->angLightDirection->Name = "angLightDirection";
			this->angLightDirection->Size = gcnew System::Drawing::Size(214, 62);
			this->angLightDirection->StartAngle = 90;
			this->angLightDirection->TabIndex = 22;
			this->ttHelp->SetToolTip(this->angLightDirection, "This controls the light direction, specified as an Azimuth angle, where north is " + "0 and the angle increases clockwise.");
			this->angLightDirection->AngleChanged += gcnew System::EventHandler(this, &RasterCategoryControl::angLightDirection_AngleChanged);
			// 
			// mwProgressBar1
			// 
			this->mwProgressBar1->Location = gcnew System::Drawing::Point(3, 482);
			this->mwProgressBar1->Name = "mwProgressBar1";
			this->mwProgressBar1->Size = gcnew System::Drawing::Size(249, 25);
			this->mwProgressBar1->TabIndex = 19;
			// 
			// tccColorRange
			// 
			this->tccColorRange->EndColor = System::Drawing::Color::Empty;
			this->tccColorRange->HueShift = 0;
			this->tccColorRange->Location = gcnew System::Drawing::Point(20, 41);
			this->tccColorRange->Name = "tccColorRange";
			this->tccColorRange->Size = gcnew System::Drawing::Size(232, 225);
			this->tccColorRange->StartColor = System::Drawing::Color::Empty;
			this->tccColorRange->TabIndex = 14;
			this->tccColorRange->UseRangeChecked = true;
			this->tccColorRange->ColorChanged += gcnew System::EventHandler<ColorRangeEventArgs^>(this, &RasterCategoryControl::tccColorRange_ColorChanged);
			// 
			// RasterCategoryControl
			// 
			this->Controls->Add(this->groupBox1);
			this->Controls->Add(this->mwProgressBar1);
			this->Controls->Add(this->btnQuick);
			this->Controls->Add(this->tccColorRange);
			this->Controls->Add(this->tabScheme);
			this->Controls->Add(this->dgvCategories);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->btnRamp);
			this->Controls->Add(this->cmdRefresh);
			this->Name = "RasterCategoryControl";
			this->Size = gcnew System::Drawing::Size(754, 511);
			this->tabScheme->ResumeLayout(false);
			this->tabStatistics->ResumeLayout(false);
			this->tabStatistics->PerformLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudSigFig))->EndInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStatistics))->EndInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudCategoryCount))->EndInit();
			this->tabGraph->ResumeLayout(false);
			this->tabGraph->PerformLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudColumns))->EndInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCategories))->EndInit();
			this->groupBox1->ResumeLayout(false);
			this->groupBox1->PerformLayout();
			this->ResumeLayout(false);

		}

		void RasterCategoryControl::cmdRefresh_Click(Object ^sender, EventArgs ^e)
		{
			_symbolizer->EditorSettings->RampColors = false;
			RefreshValues();
		}

		void RasterCategoryControl::btnRamp_Click(Object ^sender, EventArgs ^e)
		{
			_symbolizer->EditorSettings->RampColors = true;
			RefreshValues();
		}

		void RasterCategoryControl::GetSettings()
		{
			_ignoreRefresh = true;
			EditorSettings ^settings = _symbolizer->EditorSettings;
			tccColorRange->Initialize(gcnew ColorRangeEventArgs(settings->StartColor, settings->EndColor, settings->HueShift, settings->HueSatLight, settings->UseColorRange));
			UpdateTable();
			cmbInterval->SelectedItem = settings->IntervalMethod.ToString();
			UpdateStatistics(false);
			nudCategoryCount->Value = _newScheme->EditorSettings.NumBreaks;
			cmbIntervalSnapping->SelectedItem = settings->IntervalSnapMethod;
			nudSigFig->Value = settings->IntervalRoundingDigits;
			angLightDirection->Angle = safe_cast<int>(_symbolizer->ShadedRelief.LightDirection);
			dbxElevationFactor->Value = _symbolizer->ShadedRelief.ElevationFactor;
			chkHillshade->Checked = _symbolizer->ShadedRelief.IsUsed;
			_ignoreRefresh = false;
		}

		void RasterCategoryControl::SetSettings()
		{
			if (_ignoreRefresh)
			{
				return;
			}
			EditorSettings ^settings = _symbolizer->EditorSettings;
			settings->NumBreaks = safe_cast<int>(nudCategoryCount->Value);
			settings->IntervalSnapMethod = safe_cast<IntervalSnapMethods^>(cmbIntervalSnapping->SelectedItem);
			settings->IntervalRoundingDigits = safe_cast<int>(nudSigFig->Value);

		}

		void RasterCategoryControl::UpdateStatistics(bool clear)
		{

			// Graph
			SetSettings();
			breakSliderGraph1->RasterLayer = _newLayer;
			breakSliderGraph1->Title = _newLayer->LegendText;
			breakSliderGraph1->ResetExtents();
			if (_symbolizer->EditorSettings->IntervalMethod == IntervalMethods::Manual && !clear)
			{
				breakSliderGraph1->UpdateBreaks();
			}
			else
			{
				breakSliderGraph1->ResetBreaks();
			}
			Statistics ^stats = breakSliderGraph1->Statistics;

			// Stat list
			dgvStatistics->Rows->Clear();
			dgvStatistics->Rows->Add(7);
			dgvStatistics[0, 0]->Value = "Count";
			dgvStatistics[1, 0]->Value = stats->Count.ToString("#,###");
			dgvStatistics[0, 1]->Value = "Min";
			dgvStatistics[1, 1]->Value = stats->Minimum.ToString("#,###");
			dgvStatistics[0, 2]->Value = "Max";
			dgvStatistics[1, 2]->Value = stats->Maximum.ToString("#,###");
			dgvStatistics[0, 3]->Value = "Sum";
			dgvStatistics[1, 3]->Value = stats->Sum.ToString("#,###");
			dgvStatistics[0, 4]->Value = "Mean";
			dgvStatistics[1, 4]->Value = stats->Mean.ToString("#,###");
			dgvStatistics[0, 5]->Value = "Median";
			dgvStatistics[1, 5]->Value = stats->Median.ToString("#,###");
			dgvStatistics[0, 6]->Value = "Std";
			dgvStatistics[1, 6]->Value = stats->StandardDeviation.ToString("#,###");
		}

		void RasterCategoryControl::nudCategoryCount_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreRefresh)
			{
				return;
			}
			_ignoreRefresh = true;
			cmbInterval->SelectedItem = IntervalMethods::EqualInterval.ToString();
			_ignoreRefresh = false;
			RefreshValues();
		}

		void RasterCategoryControl::chkLog_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			breakSliderGraph1->LogY = chkLog->Checked;
		}

		void RasterCategoryControl::chkShowMean_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			breakSliderGraph1->ShowMean = chkShowMean->Checked;
		}

		void RasterCategoryControl::chkShowStd_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			breakSliderGraph1->ShowStandardDeviation = chkShowStd->Checked;
		}

		void RasterCategoryControl::cmbInterval_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			IntervalMethods ^method = safe_cast<IntervalMethods^>(Enum::Parse(IntervalMethods::typeid, cmbInterval->SelectedItem.ToString()));
			if (_symbolizer == nullptr)
			{
				return;
			}
			_symbolizer->EditorSettings->IntervalMethod = method;
			RefreshValues();
		}

		void RasterCategoryControl::breakSliderGraph1_SliderMoved(Object ^sender, BreakSliderEventArgs ^e)
		{
			_ignoreRefresh = true;
			cmbInterval->SelectedItem = "Manual";
			_ignoreRefresh = false;
			_symbolizer->EditorSettings->IntervalMethod = IntervalMethods::Manual;
			int index = _newScheme->Categories->IndexOf(dynamic_cast<IColorCategory^>(e->Slider->Category));
			if (index == -1)
			{
				return;
			}
			UpdateTable();
			dgvCategories->Rows[index]->Selected = true;

		}

		void RasterCategoryControl::nudColumns_ValueChanged(Object ^sender, EventArgs ^e)
		{
			breakSliderGraph1->NumColumns = safe_cast<int>(nudColumns->Value);
		}

		void RasterCategoryControl::btnAdd_Click(Object ^sender, EventArgs ^e)
		{
			nudCategoryCount->Value += 1;


		}

		void RasterCategoryControl::btnDelete_Click(Object ^sender, EventArgs ^e)
		{
			if (dgvCategories->SelectedRows->Count == 0)
			{
				return;
			}
			List<IColorCategory^> ^deleteList = gcnew List<IColorCategory^>();
			ColorCategoryCollection ^categories = _newScheme->Categories;
			int count = 0;
			for each (DataGridViewRow ^row in dgvCategories->SelectedRows)
			{
				int index = dgvCategories->Rows->IndexOf(row);
				deleteList->Add(categories[index]);
				count++;
			}
			for each (IColorCategory ^category in deleteList)
			{
				int index = categories->IndexOf(category);
				if (index > 0 && index < categories->Count - 1)
				{
					categories[index - 1]->Maximum = categories[index + 1].Minimum;
					categories[index - 1].ApplyMinMax(_newScheme->EditorSettings);
				}
				_newScheme->RemoveCategory(category);
				breakSliderGraph1->UpdateBreaks();


			}
			UpdateTable();
			_newScheme->EditorSettings->IntervalMethod = IntervalMethods::Manual;
			_newScheme->EditorSettings.NumBreaks -= count;
			UpdateStatistics(false);
		}

		void RasterCategoryControl::btnUp_Click(Object ^sender, EventArgs ^e)
		{
			if (dgvCategories->IsCurrentCellInEditMode)
			{
				dgvCategories->EndEdit();
			}
			_ignoreValidation = true;
			int index = dgvCategories->SelectedRows[0].Index;
			IColorCategory ^cat = _newScheme->Categories[index];
			if (!_newScheme->DecreaseCategoryIndex(cat))
			{
				return;
			}
			UpdateTable();
			index--;
			dgvCategories->Rows[index]->Selected = true;
			_ignoreValidation = false;
		}

		void RasterCategoryControl::btnDown_Click(Object ^sender, EventArgs ^e)
		{
			if (dgvCategories->IsCurrentCellInEditMode)
			{
				dgvCategories->EndEdit();
			}
			_ignoreValidation = true;
			int index = dgvCategories->SelectedRows[0].Index;
			IColorCategory ^cat = _newScheme->Categories[index];
			if (!_newScheme->IncreaseCategoryIndex(cat))
			{
				return;
			}
			index++;
			UpdateTable();
			dgvCategories->Rows[index]->Selected = true;
			_ignoreValidation = false;
		}

		void RasterCategoryControl::nudSigFig_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_newScheme == nullptr)
			{
				return;
			}
			_newScheme->EditorSettings->IntervalRoundingDigits = safe_cast<int>(nudSigFig->Value);


			RefreshValues();
		}

		void RasterCategoryControl::cmbIntervalSnapping_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_newScheme == nullptr)
			{
				return;
			}
			IntervalSnapMethods ^method = safe_cast<IntervalSnapMethods^>(cmbIntervalSnapping->SelectedItem);
			_newScheme->EditorSettings->IntervalSnapMethod = method;
			switch (method)
			{
				case IntervalSnapMethods::SignificantFigures:
					lblSigFig->Visible = true;
					nudSigFig->Visible = true;
					nudSigFig->Minimum = 1;
					lblSigFig->Text = "Significant Figures:";
					break;
				case IntervalSnapMethods::Rounding:
					nudSigFig->Visible = true;
					lblSigFig->Visible = true;
					nudSigFig->Minimum = 0;
					lblSigFig->Text = "Rounding Digits:";
					break;
				case IntervalSnapMethods::None:
					lblSigFig->Visible = false;
					nudSigFig->Visible = false;
					break;
				case IntervalSnapMethods::DataValue:
					lblSigFig->Visible = false;
					nudSigFig->Visible = false;
					break;
			}


			RefreshValues();
		}

		void RasterCategoryControl::DisposeObject(bool disposing)
		{
			delete breakSliderGraph1;
			if (components != nullptr && disposing)
			{
				for each (Control ^control in components->Components)
				{
					delete control;
				}
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void RasterCategoryControl::tccColorRange_ColorChanged(Object ^sender, ColorRangeEventArgs ^e)
		{
			if (_ignoreRefresh)
			{
				return;
			}
			RasterEditorSettings ^settings = _newScheme->EditorSettings;
			settings->StartColor = e->StartColor;
			settings->EndColor = e->EndColor;
			settings->UseColorRange = e->UseColorRange;
			settings->HueShift = e->HueShift;
			settings->HueSatLight = e->HSL;
		}

		void RasterCategoryControl::btnQuick_Click(Object ^sender, EventArgs ^e)
		{
			_quickSchemes->Show(btnQuick, gcnew Point(0,0));
		}

		void RasterCategoryControl::QuickSchemeClicked(Object ^sender, EventArgs ^e)
		{
			_ignoreRefresh = true;
			_newScheme->EditorSettings->NumBreaks = 2;
			nudCategoryCount->Value = 2;
			_ignoreRefresh = false;
			MenuItem ^mi = dynamic_cast<MenuItem^>(sender);
			if (mi == nullptr)
			{
				return;
			}
			ColorSchemes ^cs = safe_cast<ColorSchemes^>(Enum::Parse(ColorSchemes::typeid, mi->Text));
			_newScheme->ApplyScheme(cs, _raster);
			UpdateTable();
			UpdateStatistics(true); // if the parameter is true, even on manual, the breaks are reset.
			breakSliderGraph1->Invalidate();
		}

		void RasterCategoryControl::chkHillshade_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_symbolizer->ShadedRelief->IsUsed = chkHillshade->Checked;
		}

		void RasterCategoryControl::btnShadedRelief_Click(Object ^sender, EventArgs ^e)
		{
			_shadedReliefDialog->PropertyGrid->SelectedObject = _symbolizer->ShadedRelief.Copy();
			_shadedReliefDialog->ShowDialog();
		}

		void RasterCategoryControl::PropertyDialog_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			_symbolizer->ShadedRelief = (dynamic_cast<IShadedRelief^>(_shadedReliefDialog->PropertyGrid.SelectedObject))->Copy();
			angLightDirection->Angle = safe_cast<int>(_symbolizer->ShadedRelief.LightDirection);
			dbxElevationFactor->Value = _symbolizer->ShadedRelief.ElevationFactor;
		}

		void RasterCategoryControl::angLightDirection_AngleChanged(Object ^sender, EventArgs ^e)
		{
			_symbolizer->ShadedRelief->LightDirection = angLightDirection->Angle;
		}

		void RasterCategoryControl::dbxElevationFactor_TextChanged(Object ^sender, EventArgs ^e)
		{
			_symbolizer->ShadedRelief->ElevationFactor = safe_cast<float>(dbxElevationFactor->Value);
		}

		void RasterCategoryControl::dbxElevationFactor_TextChanged_1(Object ^sender, EventArgs ^e)
		{

		}
	}
}
