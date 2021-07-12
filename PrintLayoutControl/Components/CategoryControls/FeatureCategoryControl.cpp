#include "FeatureCategoryControl.h"
#include "../Angles/AngleControl.h"
#include "FeatureSizeRangeControl.h"
#include "TabColorControl.h"
#include "../StatisticalBreaks/BreakSliderGraph.h"
#include "../StatisticalBreaks/BreakSliderEventArgs.h"
#include "../StatisticalBreaks/BreakSlider.h"
#include "FeatureSizeRange.h"
#include "SizeRangeEventArgs.h"
#include "ColorRangeEventArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		FeatureCategoryControl::FeatureCategoryControl()
		{

			InitializeComponent();
			Configure();
		}

		FeatureCategoryControl::FeatureCategoryControl(IFeatureLayer ^layer)
		{
			InitializeComponent();
			Configure();
			Initialize(layer);
		}

		void FeatureCategoryControl::OnMouseWheel(MouseEventArgs ^e)
		{
			System::Drawing::Point ^screenLoc = PointToScreen(e->Location);
			System::Drawing::Point ^bsPoint = breakSliderGraph1->PointToClient(screenLoc);
			if (breakSliderGraph1->ClientRectangle->Contains(bsPoint))
			{
				breakSliderGraph1->DoMouseWheel(e->Delta, bsPoint->X);
				return;
			}
			UserControl::OnMouseWheel(e);
		}

		void FeatureCategoryControl::Configure()
		{
			dgvCategories->CellFormatting += dgvCategories_CellFormatting;
			dgvCategories->CellDoubleClick += dgvCategories_CellDoubleClick;
			dgvCategories->SelectionChanged += gcnew EventHandler(this, &FeatureCategoryControl::dgvCategories_SelectionChanged);
			dgvCategories->CellValidated += gcnew DataGridViewCellEventHandler(this, &FeatureCategoryControl::dgvCategories_CellValidated);
			dgvCategories->MouseDown += gcnew MouseEventHandler(this, &FeatureCategoryControl::dgvCategories_MouseDown);
			dgvCategories->Height = 456;
			cmbInterval->SelectedItem = "EqualInterval";
			tabScheme->Visible = false;
			_expressionDialog->ChangesApplied += gcnew EventHandler(this, &FeatureCategoryControl::ExpressionDialogChangesApplied);
			breakSliderGraph1->SliderSelected += gcnew System::EventHandler<BreakSliderEventArgs^>(this, &FeatureCategoryControl::breakSliderGraph1_SliderSelected);
			btnDown->Enabled = false;
			btnUp->Enabled = false;
			btnAdd->Enabled = false;
			cmbIntervalSnapping->Items->Clear();
			auto result = Enum::GetValues(IntervalSnapMethods::typeid);
			for each (auto item in result)
			{
				cmbIntervalSnapping->Items->Add(item);
			}
			cmbIntervalSnapping->SelectedItem = IntervalSnapMethods::Rounding;
			_cleanupTimer = gcnew Timer();
			_cleanupTimer->Interval = 10;
			_cleanupTimer->Tick += gcnew EventHandler(this, &FeatureCategoryControl::_cleanupTimer_Tick);

		}

		void FeatureCategoryControl::dgvCategories_MouseDown(Object ^sender, MouseEventArgs ^e)
		{
			if (_ignoreEnter)
			{
				return;
			}
			_activeCategoryIndex = dgvCategories->HitTest(e->X, e->Y).RowIndex;
		}

		void FeatureCategoryControl::_cleanupTimer_Tick(Object ^sender, EventArgs ^e)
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

		void FeatureCategoryControl::breakSliderGraph1_SliderSelected(Object ^sender, BreakSliderEventArgs ^e)
		{
			int index = breakSliderGraph1->Breaks->IndexOf(e->Slider);
			dgvCategories->Rows[index]->Selected = true;
		}

		void FeatureCategoryControl::dgvCategories_CellValidated(Object ^sender, DataGridViewCellEventArgs ^e)
		{
			if (_ignoreValidation)
			{
				return;
			}
			if (e->ColumnIndex == 2)
			{
				List<IFeatureCategory^> ^cats = _newScheme->GetCategories()->ToList();
				IFeatureCategory ^fctxt = cats[e->RowIndex];
				fctxt->LegendText = safe_cast<String^>(dgvCategories[e->ColumnIndex, e->RowIndex]->Value);
				return;
			}

			if (e->ColumnIndex != 1)
			{
				return;
			}

			BreakSlider ^b;
			List<IFeatureCategory^> ^categories = _newScheme->GetCategories()->ToList();
			IFeatureCategory ^fc = categories[e->RowIndex];
			if (safe_cast<String^>(dgvCategories[e->ColumnIndex, e->RowIndex]->Value) == fc->LegendText)
			{
				return;
			}
			_ignoreEnter = true;
			String ^exp = safe_cast<String^>(dgvCategories[e->ColumnIndex, e->RowIndex]->Value);
			fc->LegendText = exp;
			if (_newScheme->EditorSettings->ClassificationType == ClassificationTypes::Quantities)
			{
				fc->Range = gcnew Range(exp);
				if (fc->Range.Maximum != nullptr && fc->Range.Maximum > _newScheme->Statistics.Maximum)
				{
					fc->Range->Maximum = _newScheme->Statistics.Maximum;
				}
				if (fc->Range.Minimum != nullptr && fc->Range.Minimum > _newScheme->Statistics.Maximum)
				{
					fc->Range->Minimum = _newScheme->Statistics.Maximum;
				}
				if (fc->Range.Maximum != nullptr && fc->Range.Minimum < _newScheme->Statistics.Minimum)
				{
					fc->Range->Minimum = _newScheme->Statistics.Minimum;
				}
				if (fc->Range.Minimum != nullptr && fc->Range.Minimum < _newScheme->Statistics.Minimum)
				{
					fc->Range->Minimum = _newScheme->Statistics.Minimum;
				}
				fc->ApplyMinMax(_newScheme->EditorSettings);
				if (fc->Range->Minimum == nullptr && fc->Range->Maximum == nullptr)
				{
					_newScheme->ClearCategories();
					_newScheme->AddCategory(fc);

				}
				else if (fc->Range->Maximum == nullptr)
				{
					List<IFeatureCategory^> ^removeList = gcnew List<IFeatureCategory^>();

					int iPrev = e->RowIndex - 1;
					for (int i = 0; i < e->RowIndex; i++)
					{
						 // If the specified max is below the minima of a lower range, remove the lower range.
						if (categories[i]->Minimum > fc->Minimum)
						{
							removeList->Add(categories[i]);
							iPrev--;
						}
						else if (categories[i]->Maximum > fc->Minimum || i == iPrev)
						{
							// otherwise, if the maximum of a lower range is higher than the value, adjust it.
							categories[i]->Maximum = fc->Minimum;
							categories[i]->ApplyMinMax(_newScheme->EditorSettings);
						}
					}
					for (int i = e->RowIndex + 1; i < categories->Count(); i++)
					{
						// Since we have just assigned an absolute maximum, any previous categories
						// that fell above the edited category should be removed.
						removeList->Add(categories[i]);
					}
					for each (IFeatureCategory ^category in removeList)
					{
						// Do the actual removal.
						_newScheme->RemoveCategory(category);
					}
				}
				else if (fc->Range->Minimum == nullptr)
				{
					List<IFeatureCategory^> ^removeList = gcnew List<IFeatureCategory^>();

					int iNext = e->RowIndex + 1;
					for (int i = e->RowIndex + 1; i < categories->Count; i++)
					{
						// If the specified max is below the minima of a lower range, remove the lower range.
						if (categories[i]->Maximum < fc->Maximum)
						{
							removeList->Add(categories[i]);
							iNext++;
						}
						else if (categories[i]->Minimum < fc->Maximum || i == iNext)
						{
							// otherwise, if the maximum of a lower range is higher than the value, adjust it.
							categories[i]->Minimum = fc->Maximum;
							categories[i]->ApplyMinMax(_newScheme->EditorSettings);

						}
					}
					for (int i = 0; i < e->RowIndex; i++)
					{
						// Since we have just assigned an absolute minimum, any previous categories
						// that fell above the edited category should be removed.
						removeList->Add(categories[i]);
					}
					for each (IFeatureCategory ^category in removeList)
					{
						// Do the actual removal.
						_newScheme->RemoveCategory(category);
					}
				}
				else
				{
				   // We have two values.  Adjust any above or below that conflict.
					List<IFeatureCategory^> ^removeList = gcnew List<IFeatureCategory^>();
					int iPrev = e->RowIndex - 1;
					for (int i = 0; i < e->RowIndex; i++)
					{
						// If the specified max is below the minima of a lower range, remove the lower range.
						if (categories[i]->Minimum > fc->Minimum)
						{
							removeList->Add(categories[i]);
							iPrev--;
						}
						else if (categories[i]->Maximum > fc->Minimum || i == iPrev)
						{
							// otherwise, if the maximum of a lower range is higher than the value, adjust it.
							categories[i]->Maximum = fc->Minimum;
							categories[i]->ApplyMinMax(_newScheme->EditorSettings);
						}
					}
					int iNext = e->RowIndex + 1;
					for (int i = e->RowIndex + 1; i < categories->Count; i++)
					{
						// If the specified max is below the minima of a lower range, remove the lower range.
						if (categories[i]->Maximum < fc->Maximum)
						{
							removeList->Add(categories[i]);
							iNext++;
						}
						else if (categories[i]->Minimum < fc->Maximum || i == iNext)
						{
							// otherwise, if the maximum of a lower range is higher than the value, adjust it.
							categories[i]->Minimum = fc->Maximum;
							categories[i]->ApplyMinMax(_newScheme->EditorSettings);
						}
					}
					for each (IFeatureCategory ^category in removeList)
					{
						// Do the actual removal.
						_newScheme->RemoveCategory(category);
					}

				}
				_ignoreRefresh = true;
				cmbInterval->SelectedItem = IntervalMethods::Manual.ToString();
				_newScheme->EditorSettings->IntervalMethod = IntervalMethods::Manual;
				_ignoreRefresh = false;
				UpdateStatistics(false);
				_cleanupTimer->Start();
			}
			else
			{
				List<IFeatureCategory^> ^cats = _newScheme->GetCategories()->ToList();
				IFeatureCategory ^fctxt = cats[e->RowIndex];
				fctxt->FilterExpression = safe_cast<String^>(dgvCategories[e->ColumnIndex, e->RowIndex]->Value);
				return;
			}
		}

		void FeatureCategoryControl::dgvCategories_SelectionChanged(Object ^sender, EventArgs ^e)
		{
			if (breakSliderGraph1 == nullptr)
			{
				return;
			}
			if (breakSliderGraph1->Breaks == nullptr)
			{
				return;
			}
			if (_newScheme->EditorSettings.ClassificationType != ClassificationTypes::Quantities)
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

		void FeatureCategoryControl::Initialize(IFeatureLayer ^layer)
		{
			_original = layer->Symbology;
			ILegendItem ^parent = _original->GetParentItem();
			//_original.SetParentItem(null);
			_newScheme = _original->Copy();

			// _original.SetParentItem(parent); // Disconnect this from actually affecting the layers.
			_table = layer->DataSet.DataTable;
			_expressionDialog->Table = _table;
			_schemeType = GetSchemeType(layer);

			if (_schemeType != SymbolizerTypes::Polygon)
			{
				chkUseGradients->Visible = false;
				angGradientAngle->Visible = false;
			}
			else
			{
				chkUseGradients->Visible = true;
				angGradientAngle->Visible = true;
			}
			if (_schemeType == SymbolizerTypes::Point)
			{
				IPointScheme ^ps = dynamic_cast<IPointScheme^>(_newScheme);

				if (ps != nullptr)
				{
					IPointSymbolizer ^sym;
					if (ps->Categories->Count == 0 || ps->Categories[0]->Symbolizer == nullptr)
					{
						sym = gcnew PointSymbolizer();
					}
					else
					{
						sym = ps->Categories[0].Symbolizer;
					}
					_ignoreRefresh = true;
					featureSizeRangeControl1->SizeRange = gcnew FeatureSizeRange(sym,_newScheme->EditorSettings.StartSize, _newScheme->EditorSettings.EndSize);
					featureSizeRangeControl1->Initialize(gcnew SizeRangeEventArgs(_newScheme->EditorSettings.StartSize, _newScheme->EditorSettings.EndSize, sym, _newScheme->EditorSettings.UseSizeRange));
					featureSizeRangeControl1->Scheme = ps;
					featureSizeRangeControl1->Visible = true;
					_ignoreRefresh = false;
				}
			}
			else if (_schemeType == SymbolizerTypes::Line)
			{
				ILineScheme ^ls = dynamic_cast<ILineScheme^>(_newScheme);
				if (ls != nullptr)
				{
					ILineSymbolizer ^sym;
					if (ls->Categories->Count == 0 || ls->Categories[0]->Symbolizer == nullptr)
					{
						sym = gcnew LineSymbolizer();
					}
					else
					{
						sym = ls->Categories[0].Symbolizer;
					}
					_ignoreRefresh = true;
					featureSizeRangeControl1->SizeRange = gcnew FeatureSizeRange(sym, _newScheme->EditorSettings.StartSize, _newScheme->EditorSettings.EndSize);
					featureSizeRangeControl1->Initialize(gcnew SizeRangeEventArgs(_newScheme->EditorSettings.StartSize, _newScheme->EditorSettings.EndSize, sym, _newScheme->EditorSettings.UseSizeRange));
					featureSizeRangeControl1->Scheme = ls;
					featureSizeRangeControl1->Visible = true;
					_ignoreRefresh = false;
				}
			}
			else
			{
				featureSizeRangeControl1->Visible = false;
			}

			UpdateFields();

		}

		SymbolizerTypes ^FeatureCategoryControl::GetSchemeType(IFeatureLayer ^layer)
		{
			FeatureTypes ^fType = layer->DataSet.FeatureType;

			switch (fType)
			{
				case FeatureTypes::Point:
					return SymbolizerTypes::Point;
				case FeatureTypes::MultiPoint:
					return SymbolizerTypes::Point;
				case FeatureTypes::Line:
					return SymbolizerTypes::Line;
				case FeatureTypes::Polygon:
					return SymbolizerTypes::Polygon;
				default:
					return SymbolizerTypes::Unknown;
			}
		}

		void FeatureCategoryControl::UpdateFields()
		{
			cmbField->SuspendLayout();
			cmbNormField->SuspendLayout();
			cmbField->Items->Clear();
			cmbNormField->Items->Clear();
			cmbNormField->Items->Add("(None)");
			for each (DataColumn ^dc in _table->Columns)
			{
				cmbField->Items->Add(dc->ColumnName);
				if (dc->DataType == String::typeid)
				{
					continue;
				}
				if (dc->DataType == bool::typeid)
				{
					continue;
				}
				cmbNormField->Items->Add(dc->ColumnName);
			}
			cmbField->ResumeLayout();
			cmbNormField->ResumeLayout();
			GetSettings();
		}

		void FeatureCategoryControl::UpdateTable()
		{
			dgvCategories->SuspendLayout();
			dgvCategories->Rows->Clear();

			List<IFeatureCategory^> ^categories = _newScheme->GetCategories()->ToList();
			int i = 0;
			if (categories->Count > 0)
			{
				dgvCategories->Rows->Add(categories->Count);
				for each (IFeatureCategory ^category in categories)
				{
					IPointCategory ^pc = dynamic_cast<IPointCategory^>(category);
					if (pc != nullptr)
					{
						Size2D ^sz = pc->Symbolizer.GetSize();
						int w = Convert::ToInt32(sz->Width);
						if (w < 20)
						{
							w = 20;
						}
						if (w > 128)
						{
							w = 128;
						}
						int h = Convert::ToInt32(sz->Height);
						if (h < 20)
						{
							h = 20;
						}
						if (h > 128)
						{
							h = 128;
						}
						dgvCategories[0, i]->Value = gcnew Bitmap(w, h);
						dgvCategories->Rows[i]->Height = h;

					}


					dgvCategories[1, i]->Value = category->LegendText;
					if (_table == nullptr)
					{
						continue;
					}
					String ^exp = category->FilterExpression;
					String ^excluded = _newScheme->EditorSettings.ExcludeExpression;

					if (!String::IsNullOrEmpty(excluded))
					{
						exp = exp + " AND NOT ( " + _newScheme->EditorSettings.ExcludeExpression + ")";
					}
					int count = 0;
					try
					{
						count = _table->Select(exp)->Length;
					}
					catch (Exception ^ex)
					{
						System::Diagnostics::Debug::WriteLine(ex->ToString());
					}

					dgvCategories[2, i]->Value = category->LegendText;
					dgvCategories[3, i]->Value = count;
					i++;
				}
			}
			dgvCategories->ResumeLayout();
			dgvCategories->Invalidate();
		}

		double FeatureCategoryControl::Maximum::get()
		{
			return _maximum;
		}

		void FeatureCategoryControl::Maximum::set(double value)
		{
			_maximum = value;
		}

		double FeatureCategoryControl::Minimum::get()
		{
			return _minimum;
		}

		void FeatureCategoryControl::Minimum::set(double value)
		{
			_minimum = value;
		}

		void FeatureCategoryControl::ApplyChanges()
		{
			OnApplyChanges();
		}

		void FeatureCategoryControl::OnApplyChanges()
		{
			// SetSettings(); When applying a scheme settings are set, so don't bother here.
			_original->CopyProperties(_newScheme);
			_original->ResumeEvents();

			ChangesApplied(_original, gcnew EventArgs());
		}

		void FeatureCategoryControl::cmbField_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			RefreshValues();

		}

		void FeatureCategoryControl::RefreshValues()
		{
			if (_ignoreRefresh)
			{
				return;
			}
			SetSettings();

			if (_newScheme->EditorSettings->ClassificationType == ClassificationTypes::Custom || cmbField->SelectedItem == nullptr)
			{
				_newScheme->RegenerateColors();
				UpdateTable();
				return;
			}
			_newScheme->CreateCategories(_table);
			UpdateTable();
			UpdateStatistics(true); // if the parameter is true, even on manual, the breaks are reset.
			breakSliderGraph1->Invalidate();
		}

		void FeatureCategoryControl::dgvCategories_CellDoubleClick(Object ^sender, DataGridViewCellEventArgs ^e)
		{
			int count = _newScheme->GetCategories()->Count();
			if (e->ColumnIndex == 0 && e->RowIndex < count)
			{
				if (_schemeType == SymbolizerTypes::Point)
				{
					IPointScheme ^ps = dynamic_cast<IPointScheme^>(_newScheme);
					if (ps != nullptr)
					{
						IPointSymbolizer ^pointSym = ps->Categories[e->RowIndex].Symbolizer;
						DetailedPointSymbolDialog ^dlg = gcnew DetailedPointSymbolDialog(pointSym);
						dlg->ShowDialog();
						IPointSymbolizer ^selPoint = pointSym->Copy();
						selPoint->SetFillColor(Color::Cyan);
						ps->Categories[e->RowIndex]->SelectionSymbolizer = selPoint;

					}

				}
				else if (_schemeType == SymbolizerTypes::Line)
				{
					ILineScheme ^ls = dynamic_cast<ILineScheme^>(_newScheme);
					if (ls != nullptr)
					{
						ILineSymbolizer ^lineSym = ls->Categories[e->RowIndex].Symbolizer;
						DetailedLineSymbolDialog ^dlg = gcnew DetailedLineSymbolDialog(lineSym);
						dlg->ShowDialog();
						ILineSymbolizer ^selLine = lineSym->Copy();
						selLine->SetFillColor(Color::Cyan);
						ls->Categories[e->RowIndex]->SelectionSymbolizer = selLine;
					}

				}
				else if (_schemeType == SymbolizerTypes::Polygon)
				{
					IPolygonScheme ^ps = dynamic_cast<IPolygonScheme^>(_newScheme);
					if (ps != nullptr)
					{
						IPolygonSymbolizer ^polySym = ps->Categories[e->RowIndex].Symbolizer;
						DetailedPolygonSymbolDialog ^dlg = gcnew DetailedPolygonSymbolDialog(polySym);
						dlg->ShowDialog();
						IPolygonSymbolizer ^selPoly = polySym->Copy();
						selPoly->SetFillColor(Color::Cyan);
						selPoly->OutlineSymbolizer.SetFillColor(Color::DarkCyan);
						ps->Categories[e->RowIndex]->SelectionSymbolizer = selPoly;
					}

				}
			}
			else if (e->ColumnIndex == 1 && e->RowIndex < count)
			{
				if (_newScheme->EditorSettings.ClassificationType != ClassificationTypes::Custom)
				{
					MessageBox::Show(MessageStrings::CustomOnly);
					return;
				}
				_expressionIsExclude = false;
				List<IFeatureCategory^> ^cats = _newScheme->GetCategories()->ToList();
				_expressionDialog->Expression = cats[e->RowIndex]->FilterExpression;
				_expressionDialog->ShowDialog(this);
			}
		}

		void FeatureCategoryControl::dgvCategories_CellFormatting(Object ^sender, DataGridViewCellFormattingEventArgs ^e)
		{
			if (_newScheme == nullptr)
			{
				return;
			}
			int count = _newScheme->GetCategories()->Count();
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


				IPointScheme ^ps = dynamic_cast<IPointScheme^>(_newScheme);
				if (ps != nullptr)
				{
					Size2D ^sz = ps->Categories[e->RowIndex].Symbolizer.GetSize();
					int w = safe_cast<int>(sz->Width);
					int h = safe_cast<int>(sz->Height);
					if (w > 128)
					{
						w = 128;
					}
					if (w < 1)
					{
						w = 1;
					}
					if (h > 128)
					{
						h = 128;
					}
					if (h < 1)
					{
						h = 1;
					}
					int x = img->Width / 2 - w / 2;
					int y = img->Height / 2 - h / 2;
					Rectangle ^rect = gcnew Rectangle(x, y, w, h);
					_newScheme->DrawCategory(e->RowIndex, g, rect);
				}
				else
				{
					Rectangle ^rect = gcnew Rectangle(0, 0, img->Width, img->Height);
					_newScheme->DrawCategory(e->RowIndex, g, rect);
				}


			}
			delete g;
		}

		void FeatureCategoryControl::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(FeatureCategoryControl::typeid);
			System::Windows::Forms::DataGridViewCellStyle ^dataGridViewCellStyle3 = gcnew System::Windows::Forms::DataGridViewCellStyle();
			System::Windows::Forms::DataGridViewCellStyle ^dataGridViewCellStyle4 = gcnew System::Windows::Forms::DataGridViewCellStyle();
			this->cmbField = gcnew System::Windows::Forms::ComboBox();
			this->lblFieldName = gcnew System::Windows::Forms::Label();
			this->ttHelp = gcnew System::Windows::Forms::ToolTip(this->components);
			this->btnRamp = gcnew System::Windows::Forms::Button();
			this->cmdRefresh = gcnew System::Windows::Forms::Button();
			this->btnExclude = gcnew System::Windows::Forms::Button();
			this->radUniqueValues = gcnew System::Windows::Forms::RadioButton();
			this->radQuantities = gcnew System::Windows::Forms::RadioButton();
			this->dataGridViewImageColumn1 = gcnew System::Windows::Forms::DataGridViewImageColumn();
			this->btnAdd = gcnew System::Windows::Forms::Button();
			this->btnDelete = gcnew System::Windows::Forms::Button();
			this->btnUp = gcnew System::Windows::Forms::Button();
			this->btnDown = gcnew System::Windows::Forms::Button();
			this->tabScheme = gcnew System::Windows::Forms::TabControl();
			this->featureSizeRangeControl1 = gcnew TopoGraphicxGIS::Components::FeatureSizeRangeControl();
			this->chkUseGradients = gcnew System::Windows::Forms::CheckBox();
			this->angGradientAngle = gcnew TopoGraphicxGIS::Components::AngleControl();
			this->tabStatistics = gcnew System::Windows::Forms::TabPage();
			this->label3 = gcnew System::Windows::Forms::Label();
			this->cmbNormField = gcnew System::Windows::Forms::ComboBox();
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
			this->radCustom = gcnew System::Windows::Forms::RadioButton();
			this->tccColorRange = gcnew TopoGraphicxGIS::Components::TabColorControl();
			this->tabScheme->SuspendLayout();
			this->tabStatistics->SuspendLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudSigFig))->BeginInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStatistics))->BeginInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudCategoryCount))->BeginInit();
			this->tabGraph->SuspendLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudColumns))->BeginInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvCategories))->BeginInit();
			this->SuspendLayout();
			// 
			// cmbField
			// 
			this->cmbField->FormattingEnabled = true;
			this->cmbField->Location = gcnew System::Drawing::Point(335, 8);
			this->cmbField->Name = "cmbField";
			this->cmbField->Size = gcnew System::Drawing::Size(128, 21);
			this->cmbField->TabIndex = 8;
			this->cmbField->SelectedIndexChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::cmbField_SelectedIndexChanged);
			// 
			// lblFieldName
			// 
			this->lblFieldName->AutoSize = true;
			this->lblFieldName->Location = gcnew System::Drawing::Point(288, 11);
			this->lblFieldName->Name = "lblFieldName";
			this->lblFieldName->Size = gcnew System::Drawing::Size(32, 13);
			this->lblFieldName->TabIndex = 7;
			this->lblFieldName->Text = "&Field:";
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
			this->btnRamp->Click += gcnew System::EventHandler(this, &FeatureCategoryControl::btnRamp_Click);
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
			this->cmdRefresh->Click += gcnew System::EventHandler(this, &FeatureCategoryControl::cmdRefresh_Click);
			// 
			// btnExclude
			// 
			this->btnExclude->Location = gcnew System::Drawing::Point(16, 145);
			this->btnExclude->Name = "btnExclude";
			this->btnExclude->Size = gcnew System::Drawing::Size(214, 23);
			this->btnExclude->TabIndex = 19;
			this->btnExclude->Text = "Exclude Members";
			this->ttHelp->SetToolTip(this->btnExclude, "Design a filter expression so that only members not selected by this expression w" + "ill be counted.");
			this->btnExclude->UseVisualStyleBackColor = true;
			this->btnExclude->Click += gcnew System::EventHandler(this, &FeatureCategoryControl::btnExclude_Click);
			// 
			// radUniqueValues
			// 
			this->radUniqueValues->AutoSize = true;
			this->radUniqueValues->Checked = true;
			this->radUniqueValues->Location = gcnew System::Drawing::Point(95, 9);
			this->radUniqueValues->Name = "radUniqueValues";
			this->radUniqueValues->Size = gcnew System::Drawing::Size(94, 17);
			this->radUniqueValues->TabIndex = 0;
			this->radUniqueValues->TabStop = true;
			this->radUniqueValues->Text = "&Unique Values";
			this->radUniqueValues->UseVisualStyleBackColor = true;
			this->radUniqueValues->CheckedChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::radUniqueValues_CheckedChanged);
			// 
			// radQuantities
			// 
			this->radQuantities->AutoSize = true;
			this->radQuantities->Location = System::Drawing::Point(202, 9);
			this->radQuantities->Name = "radQuantities";
			this->radQuantities->Size = System::Drawing::Size(72, 17);
			this->radQuantities->TabIndex = 1;
			this->radQuantities->Text = "&Quantities";
			this->radQuantities->UseVisualStyleBackColor = true;
			this->radQuantities->CheckedChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::radQuantities_CheckedChanged);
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
			this->btnAdd->Location = gcnew System::Drawing::Point(470, 20);
			this->btnAdd->Name = "btnAdd";
			this->btnAdd->Size = gcnew System::Drawing::Size(34, 23);
			this->btnAdd->TabIndex = 15;
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &FeatureCategoryControl::btnAdd_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Image = TopoGraphicxGIS::Images::delete_Renamed;
			this->btnDelete->Location = gcnew System::Drawing::Point(510, 20);
			this->btnDelete->Name = "btnDelete";
			this->btnDelete->Size = gcnew System::Drawing::Size(34, 23);
			this->btnDelete->TabIndex = 16;
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &FeatureCategoryControl::btnDelete_Click);
			// 
			// btnUp
			// 
			this->btnUp->Image = TopoGraphicxGIS::Images::up;
			this->btnUp->Location = gcnew System::Drawing::Point(550, 20);
			this->btnUp->Name = "btnUp";
			this->btnUp->Size = gcnew System::Drawing::Size(34, 23);
			this->btnUp->TabIndex = 17;
			this->btnUp->UseVisualStyleBackColor = true;
			this->btnUp->Click += gcnew System::EventHandler(this, &FeatureCategoryControl::btnUp_Click);
			// 
			// btnDown
			// 
			this->btnDown->Image = TopoGraphicxGIS::Images::down;
			this->btnDown->Location = gcnew System::Drawing::Point(590, 20);
			this->btnDown->Name = "btnDown";
			this->btnDown->Size = gcnew System::Drawing::Size(34, 23);
			this->btnDown->TabIndex = 18;
			this->btnDown->UseVisualStyleBackColor = true;
			this->btnDown->Click += gcnew System::EventHandler(this, &FeatureCategoryControl::btnDown_Click);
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
			// featureSizeRangeControl1
			// 
			this->featureSizeRangeControl1->Location = gcnew System::Drawing::Point(20, 272);
			this->featureSizeRangeControl1->Name = "featureSizeRangeControl1";
			this->featureSizeRangeControl1->Scheme = nullptr;
			this->featureSizeRangeControl1->Size = gcnew System::Drawing::Size(232, 229);
			this->featureSizeRangeControl1->SizeRange = nullptr;
			this->featureSizeRangeControl1->TabIndex = 13;
			this->featureSizeRangeControl1->SizeRangeChanged += gcnew System::EventHandler<SizeRangeEventArgs^>(this, &FeatureCategoryControl::pointSizeRangeControl1_SizeRangeChanged);
			// 
			// chkUseGradients
			// 
			this->chkUseGradients->AutoSize = true;
			this->chkUseGradients->Location = gcnew System::Drawing::Point(20, 294);
			this->chkUseGradients->Name = "chkUseGradients";
			this->chkUseGradients->Size = gcnew System::Drawing::Size(93, 17);
			this->chkUseGradients->TabIndex = 11;
			this->chkUseGradients->Text = "Use &Gradients";
			this->chkUseGradients->UseVisualStyleBackColor = true;
			this->chkUseGradients->CheckedChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::chkUseGradients_CheckedChanged);
			// 
			// angGradientAngle
			// 
			this->angGradientAngle->Angle = 0;
			this->angGradientAngle->BackColor = System::Drawing::Color::Transparent;
			this->angGradientAngle->Clockwise = false;
			this->angGradientAngle->Enabled = false;
			this->angGradientAngle->KnobColor = System::Drawing::Color::Green;
			this->angGradientAngle->Location = gcnew System::Drawing::Point(20, 325);
			this->angGradientAngle->Name = "angGradientAngle";
			this->angGradientAngle->Size = gcnew System::Drawing::Size(205, 60);
			this->angGradientAngle->StartAngle = 0;
			this->angGradientAngle->TabIndex = 12;
			this->angGradientAngle->AngleChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::angGradientAngle_AngleChanged);
			// 
			// tabStatistics
			// 
			this->tabStatistics->Controls->Add(this->label3);
			this->tabStatistics->Controls->Add(this->cmbNormField);
			this->tabStatistics->Controls->Add(this->btnExclude);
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
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = gcnew System::Drawing::Point(8, 10);
			this->label3->Name = "label3";
			this->label3->Size = gcnew System::Drawing::Size(95, 13);
			this->label3->TabIndex = 21;
			this->label3->Text = "Normalization Field";
			// 
			// cmbNormField
			// 
			this->cmbNormField->FormattingEnabled = true;
			this->cmbNormField->Location = gcnew System::Drawing::Point(109, 7);
			this->cmbNormField->Name = "cmbNormField";
			this->cmbNormField->Size = gcnew System::Drawing::Size(121, 21);
			this->cmbNormField->TabIndex = 20;
			this->cmbNormField->SelectedIndexChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::cmbNormField_SelectedIndexChanged);
			// 
			// nudSigFig
			// 
			this->nudSigFig->Location = gcnew System::Drawing::Point(110, 103);
			this->nudSigFig->Maximum = System::Decimal(gcnew array<int>(4) {16, 0, 0, 0});
			this->nudSigFig->Name = "nudSigFig";
			this->nudSigFig->Size = gcnew System::Drawing::Size(51, 20);
			this->nudSigFig->TabIndex = 18;
			this->nudSigFig->ValueChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::nudSigFig_ValueChanged);
			// 
			// lblSigFig
			// 
			this->lblSigFig->AutoSize = true;
			this->lblSigFig->Location = gcnew System::Drawing::Point(19, 103);
			this->lblSigFig->Name = "lblSigFig";
			this->lblSigFig->Size = gcnew System::Drawing::Size(85, 13);
			this->lblSigFig->TabIndex = 17;
			this->lblSigFig->Text = "Rounding Digits:";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = gcnew System::Drawing::Point(30, 75);
			this->label1->Name = "label1";
			this->label1->Size = gcnew System::Drawing::Size(73, 13);
			this->label1->TabIndex = 16;
			this->label1->Text = "Interval Snap:";
			// 
			// cmbIntervalSnapping
			// 
			this->cmbIntervalSnapping->FormattingEnabled = true;
			this->cmbIntervalSnapping->Location = gcnew System::Drawing::Point(109, 72);
			this->cmbIntervalSnapping->Name = "cmbIntervalSnapping";
			this->cmbIntervalSnapping->Size = gcnew System::Drawing::Size(121, 21);
			this->cmbIntervalSnapping->TabIndex = 15;
			this->cmbIntervalSnapping->SelectedIndexChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::cmbIntervalSnapping_SelectedIndexChanged);
			// 
			// dgvStatistics
			// 
			this->dgvStatistics->AllowUserToAddRows = false;
			this->dgvStatistics->AllowUserToDeleteRows = false;
			dataGridViewCellStyle3->BackColor = System::Drawing::Color::AntiqueWhite;
			this->dgvStatistics->AlternatingRowsDefaultCellStyle = dataGridViewCellStyle3;
			dataGridViewCellStyle4->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleRight;
			dataGridViewCellStyle4->BackColor = System::Drawing::SystemColors::Control;
			dataGridViewCellStyle4->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			dataGridViewCellStyle4->ForeColor = System::Drawing::SystemColors::WindowText;
			dataGridViewCellStyle4->SelectionBackColor = System::Drawing::SystemColors::Highlight;
			dataGridViewCellStyle4->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
			dataGridViewCellStyle4->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
			this->dgvStatistics->ColumnHeadersDefaultCellStyle = dataGridViewCellStyle4;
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
			this->label2->Location = gcnew System::Drawing::Point(19, 41);
			this->label2->Name = "label2";
			this->label2->Size = gcnew System::Drawing::Size(84, 13);
			this->label2->TabIndex = 11;
			this->label2->Text = "Interval Method:";
			// 
			// cmbInterval
			// 
			this->cmbInterval->FormattingEnabled = true;
			this->cmbInterval->Items->AddRange(gcnew array<System::Object^>(3) {"EqualInterval", "Manual", "Quantile"});
			this->cmbInterval->Location = gcnew System::Drawing::Point(109, 41);
			this->cmbInterval->Name = "cmbInterval";
			this->cmbInterval->Size = gcnew System::Drawing::Size(121, 21);
			this->cmbInterval->TabIndex = 10;
			this->cmbInterval->SelectedIndexChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::cmbInterval_SelectedIndexChanged);
			// 
			// nudCategoryCount
			// 
			this->nudCategoryCount->Enabled = false;
			this->nudCategoryCount->Location = gcnew System::Drawing::Point(93, 181);
			this->nudCategoryCount->Name = "nudCategoryCount";
			this->nudCategoryCount->Size = gcnew System::Drawing::Size(45, 20);
			this->nudCategoryCount->TabIndex = 6;
			this->nudCategoryCount->Value = System::Decimal(gcnew array<int>(4) {5, 0, 0, 0});
			this->nudCategoryCount->ValueChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::nudCategoryCount_ValueChanged);
			// 
			// lblBreaks
			// 
			this->lblBreaks->AutoSize = true;
			this->lblBreaks->Location = gcnew System::Drawing::Point(19, 181);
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
			this->nudColumns->ValueChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::nudColumns_ValueChanged);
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
			this->chkLog->CheckedChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::chkLog_CheckedChanged);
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
			this->chkShowStd->CheckedChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::chkShowStd_CheckedChanged);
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
			this->chkShowMean->CheckedChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::chkShowMean_CheckedChanged);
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
			this->breakSliderGraph1->Scheme = nullptr;
			this->breakSliderGraph1->ShowMean = false;
			this->breakSliderGraph1->ShowStandardDeviation = false;
			this->breakSliderGraph1->Size = gcnew System::Drawing::Size(471, 180);
			this->breakSliderGraph1->TabIndex = 10;
			this->breakSliderGraph1->Text = "breakSliderGraph1";
			this->breakSliderGraph1->Title = "Statistical Breaks:";
			this->breakSliderGraph1->TitleColor = System::Drawing::Color::Black;
			this->breakSliderGraph1->TitleFont = gcnew System::Drawing::Font("Arial", 20.0F, System::Drawing::FontStyle::Bold);
			this->breakSliderGraph1->SliderMoved += gcnew System::EventHandler<BreakSliderEventArgs^>(this, &FeatureCategoryControl::breakSliderGraph1_SliderMoved);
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
			// radCustom
			// 
			this->radCustom->AutoSize = true;
			this->radCustom->Location = gcnew System::Drawing::Point(20, 8);
			this->radCustom->Name = "radCustom";
			this->radCustom->Size = gcnew System::Drawing::Size(60, 17);
			this->radCustom->TabIndex = 20;
			this->radCustom->TabStop = true;
			this->radCustom->Text = "Custom";
			this->radCustom->UseVisualStyleBackColor = true;
			this->radCustom->CheckedChanged += gcnew System::EventHandler(this, &FeatureCategoryControl::radCustom_CheckedChanged);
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
			this->tccColorRange->ColorChanged += gcnew System::EventHandler<ColorRangeEventArgs^>(this, &FeatureCategoryControl::tccColorRange_ColorChanged);
			// 
			// FeatureCategoryControl
			// 
			this->Controls->Add(this->chkUseGradients);
			this->Controls->Add(this->angGradientAngle);
			this->Controls->Add(this->featureSizeRangeControl1);
			this->Controls->Add(this->tccColorRange);
			this->Controls->Add(this->tabScheme);
			this->Controls->Add(this->dgvCategories);
			this->Controls->Add(this->radCustom);
			this->Controls->Add(this->btnDown);
			this->Controls->Add(this->btnUp);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->radQuantities);
			this->Controls->Add(this->radUniqueValues);
			this->Controls->Add(this->btnRamp);
			this->Controls->Add(this->cmdRefresh);
			this->Controls->Add(this->lblFieldName);
			this->Controls->Add(this->cmbField);
			this->Name = "FeatureCategoryControl";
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
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		void FeatureCategoryControl::chkUseGradients_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			angGradientAngle->Enabled = chkUseGradients->Checked;
		}

		void FeatureCategoryControl::angGradientAngle_AngleChanged(Object ^sender, EventArgs ^e)
		{
			_newScheme->EditorSettings->GradientAngle = angGradientAngle->Angle;
		}

		void FeatureCategoryControl::cmdRefresh_Click(Object ^sender, EventArgs ^e)
		{
			_newScheme->EditorSettings->RampColors = false;
			RefreshValues();
		}

		void FeatureCategoryControl::btnRamp_Click(Object ^sender, EventArgs ^e)
		{
			_newScheme->EditorSettings->RampColors = true;
			RefreshValues();
		}

		void FeatureCategoryControl::GetSettings()
		{
			_ignoreRefresh = true;
			FeatureEditorSettings ^settings = _newScheme->EditorSettings;
			switch (settings->ClassificationType)
			{
				case ClassificationTypes::Custom:
					radCustom->Checked = true;
					break;
				case ClassificationTypes::Quantities:
					radQuantities->Checked = true;
					nudCategoryCount->Value = settings->NumBreaks;
					break;
				case ClassificationTypes::UniqueValues:
					radUniqueValues->Checked = true;
					break;
			}

			cmbField->SelectedItem = settings->FieldName;
			tccColorRange->Initialize(gcnew ColorRangeEventArgs(settings->StartColor, settings->EndColor, settings->HueShift, settings->HueSatLight, settings->UseColorRange));
			chkUseGradients->Checked = settings->UseGradient;
			angGradientAngle->Angle = settings->GradientAngle;
			UpdateTable();
			cmbInterval->SelectedItem = settings->IntervalMethod.ToString();
			if (settings->ClassificationType == ClassificationTypes::Quantities)
			{
				UpdateStatistics(false);
			}
			_ignoreRefresh = false;
			cmbIntervalSnapping->SelectedItem = settings->IntervalSnapMethod;
			nudSigFig->Value = settings->IntervalRoundingDigits;

		   // featureSizeRangeControl1.Initialize(new SizeRangeEventArgs(settings.StartSize, settings.EndSize, settings.TemplateSymbolizer, settings.UseSizeRange));

		}

		void FeatureCategoryControl::SetSettings()
		{
			if (_ignoreRefresh)
			{
				return;
			}
			FeatureEditorSettings ^settings = _newScheme->EditorSettings;
			if (radUniqueValues->Checked)
			{
				settings->ClassificationType = ClassificationTypes::UniqueValues;
			}
			if (radQuantities->Checked)
			{
				settings->ClassificationType = ClassificationTypes::Quantities;
			}
			if (radCustom->Checked)
			{
				settings->ClassificationType = ClassificationTypes::Custom;
			}
			settings->NumBreaks = safe_cast<int>(nudCategoryCount->Value);
			settings->FieldName = safe_cast<String^>(cmbField->SelectedItem);

			settings->UseGradient = chkUseGradients->Checked;
			settings->GradientAngle = angGradientAngle->Angle;
			settings->IntervalSnapMethod = safe_cast<IntervalSnapMethods^>(cmbIntervalSnapping->SelectedItem);
			settings->IntervalRoundingDigits = safe_cast<int>(nudSigFig->Value);

			featureSizeRangeControl1->UpdateControls();

		}

		void FeatureCategoryControl::radQuantities_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreRefresh)
			{
				return;
			}
			String ^currentName = safe_cast<String^>(cmbField->SelectedItem);
			if (radQuantities->Checked)
			{
				cmbField->Items->Clear();
				for each (DataColumn ^column in _table->Columns)
				{
					if (column->DataType == String::typeid)
					{
						continue;
					}
					if (column->DataType == bool::typeid)
					{
						continue;
					}
					cmbField->Items->Add(column->ColumnName);
				}
				if (currentName != nullptr && cmbField->Items->Contains(currentName))
				{
					cmbField->SelectedItem = currentName;
				}
				else
				{
					if (cmbField->Items->Count > 0)
					{
						cmbField->SelectedItem = cmbField->Items[0];
					}
				}
				nudCategoryCount->Enabled = true;
				tabScheme->Visible = true;
				dgvCategories->Height = 217;
				UpdateStatistics(false);
			}
			else
			{
				cmbField->Items->Clear();
				for each (DataColumn ^column in _table->Columns)
				{
					cmbField->Items->Add(column->ColumnName);
				}
				nudCategoryCount->Enabled = false;
				tabScheme->Visible = false;
				dgvCategories->Height = 456;


				if (currentName != nullptr && cmbField->Items->Contains(currentName))
				{
					cmbField->SelectedItem = currentName;
				}

			}
			if (currentName != nullptr)
			{
				cmbField->SelectedItem = currentName;
			}
		}

		void FeatureCategoryControl::UpdateStatistics(bool clear)
		{
			if (_newScheme->EditorSettings.ClassificationType != ClassificationTypes::Quantities)
			{
				return;
			}
			// Graph
			SetSettings();
			breakSliderGraph1->Scheme = _newScheme;
			breakSliderGraph1->Fieldname = safe_cast<String^>(cmbField->SelectedItem);
			breakSliderGraph1->Title = safe_cast<String^>(cmbField->SelectedItem);
			breakSliderGraph1->Table = _table;
			breakSliderGraph1->ResetExtents();
			if (_newScheme->EditorSettings->IntervalMethod == IntervalMethods::Manual && !clear)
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

		void FeatureCategoryControl::nudCategoryCount_ValueChanged(Object ^sender, EventArgs ^e)
		{
			_ignoreRefresh = true;
			cmbInterval->SelectedItem = IntervalMethods::EqualInterval.ToString();
			_ignoreRefresh = false;
			RefreshValues();
		}

		void FeatureCategoryControl::chkLog_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			breakSliderGraph1->LogY = chkLog->Checked;
		}

		void FeatureCategoryControl::chkShowMean_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			breakSliderGraph1->ShowMean = chkShowMean->Checked;
		}

		void FeatureCategoryControl::chkShowStd_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			breakSliderGraph1->ShowStandardDeviation = chkShowStd->Checked;
		}

		void FeatureCategoryControl::cmbInterval_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			IntervalMethods ^method = safe_cast<IntervalMethods^>(Enum::Parse(IntervalMethods::typeid, cmbInterval->SelectedItem.ToString()));
			if (_newScheme == nullptr)
			{
				return;
			}
			_newScheme->EditorSettings->IntervalMethod = method;
			RefreshValues();
		}

		void FeatureCategoryControl::breakSliderGraph1_SliderMoved(Object ^sender, BreakSliderEventArgs ^e)
		{
			_ignoreRefresh = true;
			cmbInterval->SelectedItem = "Manual";
			_ignoreRefresh = false;
			_newScheme->EditorSettings->IntervalMethod = IntervalMethods::Manual;
			List<IFeatureCategory^> ^cats = _newScheme->GetCategories()->ToList();
			int index = cats->IndexOf(dynamic_cast<IFeatureCategory^>(e->Slider->Category));
			if (index == -1)
			{
				return;
			}
			UpdateTable();
			dgvCategories->Rows[index]->Selected = true;

		}

		void FeatureCategoryControl::nudColumns_ValueChanged(Object ^sender, EventArgs ^e)
		{
			breakSliderGraph1->NumColumns = safe_cast<int>(nudColumns->Value);
		}

		void FeatureCategoryControl::btnAdd_Click(Object ^sender, EventArgs ^e)
		{

			if (_newScheme->EditorSettings.ClassificationType != ClassificationTypes::Quantities)
			{

				_newScheme->AddCategory(_newScheme->CreateRandomCategory(""));
				UpdateTable();
				dgvCategories->ClearSelection();
				dgvCategories->Rows[dgvCategories->Rows->Count - 1]->Selected = true;
				_expressionDialog->ShowDialog(this);
			}
			else
			{
				nudCategoryCount->Value += 1;
			}

		}

		void FeatureCategoryControl::ExpressionDialogChangesApplied(Object ^sender, EventArgs ^e)
		{
			if (_expressionIsExclude)
			{
				ApplyExcludeExpression(_expressionDialog->Expression);
				return;
			}
			ApplyCategoryExpression(_expressionDialog->Expression);
		}

		void FeatureCategoryControl::ApplyExcludeExpression(String ^expression)
		{
			_newScheme->EditorSettings->ExcludeExpression = expression;
			RefreshValues();
		}

		void FeatureCategoryControl::ApplyCategoryExpression(String ^expression)
		{
			List<IFeatureCategory^> ^cats = _newScheme->GetCategories()->ToList();
			List<int> ^indices = gcnew List<int>();
			for each (DataGridViewRow ^row in dgvCategories->SelectedRows)
			{
				cats[row->Index]->FilterExpression = expression;
				cats[row->Index]->DisplayExpression();
				indices->Add(row->Index);
			}
			UpdateTable();
			for each (int index in indices)
			{
				dgvCategories->Rows[index]->Selected = true;
			}
		}

		void FeatureCategoryControl::btnDelete_Click(Object ^sender, EventArgs ^e)
		{
			if (dgvCategories->SelectedRows->Count == 0)
			{
				return;
			}
			List<IFeatureCategory^> ^deleteList = gcnew List<IFeatureCategory^>();
			List<IFeatureCategory^> ^categories = _newScheme->GetCategories()->ToList();
			int count = 0;
			for each (DataGridViewRow ^row in dgvCategories->SelectedRows)
			{
				int index = dgvCategories->Rows->IndexOf(row);
				deleteList->Add(categories[index]);
				count++;
			}
			for each (IFeatureCategory ^category in deleteList)
			{
				if (_newScheme->EditorSettings->ClassificationType == ClassificationTypes::Quantities)
				{
					int index = categories->IndexOf(category);
					if (index > 0 && index < categories->Count - 1)
					{
						categories[index - 1]->Maximum = categories[index + 1]->Minimum;
						categories[index - 1]->ApplyMinMax(_newScheme->EditorSettings);
					}
					_newScheme->RemoveCategory(category);
					breakSliderGraph1->UpdateBreaks();
				}
				else
				{
					_newScheme->RemoveCategory(category);
				}


			}
			UpdateTable();
			if (_newScheme->EditorSettings->ClassificationType == ClassificationTypes::Quantities)
			{
				_newScheme->EditorSettings->IntervalMethod = IntervalMethods::Manual;
				_newScheme->EditorSettings.NumBreaks -= count;
				UpdateStatistics(false);
			}
		}

		void FeatureCategoryControl::radCustom_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_newScheme->EditorSettings->ClassificationType = ClassificationTypes::Custom;
			UpdateTitle();
			UpdateTable();
			if (radCustom->Checked)
			{
				btnUp->Enabled = true;
				btnDown->Enabled = true;
				cmbField->Enabled = false;
			}
			else
			{
				btnUp->Enabled = false;
				btnDown->Enabled = false;
				cmbField->Enabled = true;
			}
		}

		void FeatureCategoryControl::UpdateTitle()
		{
			if (!radCustom->Checked && _newScheme->EditorSettings.FieldName != nullptr)
			{
				_newScheme->AppearsInLegend = true;
			}
			else
			{
				_newScheme->AppearsInLegend = false;
				for each (IFeatureCategory ^category in _newScheme->GetCategories())
				{
					category->DisplayExpression();
				}
			}

		}

		void FeatureCategoryControl::radUniqueValues_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			btnAdd->Enabled = !radUniqueValues->Checked;
		}

		void FeatureCategoryControl::btnUp_Click(Object ^sender, EventArgs ^e)
		{
			if (dgvCategories->IsCurrentCellInEditMode)
			{
				dgvCategories->EndEdit();
			}
			_ignoreValidation = true;
			int index = dgvCategories->SelectedRows[0].Index;
			IFeatureCategory ^cat = _newScheme->GetCategories()->ToList()[index];
			if (!_newScheme->DecreaseCategoryIndex(cat))
			{
				return;
			}
			UpdateTable();
			index--;
			dgvCategories->Rows[index]->Selected = true;
			_ignoreValidation = false;
		}

		void FeatureCategoryControl::btnDown_Click(Object ^sender, EventArgs ^e)
		{
			if (dgvCategories->IsCurrentCellInEditMode)
			{
				dgvCategories->EndEdit();
			}
			_ignoreValidation = true;
			int index = dgvCategories->SelectedRows[0].Index;
			IFeatureCategory ^cat = _newScheme->GetCategories()->ToList()[index];
			if (!_newScheme->IncreaseCategoryIndex(cat))
			{
				return;
			}
			index++;
			UpdateTable();
			dgvCategories->Rows[index]->Selected = true;
			_ignoreValidation = false;
		}

		void FeatureCategoryControl::nudSigFig_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_newScheme == nullptr)
			{
				return;
			}
			_newScheme->EditorSettings->IntervalRoundingDigits = safe_cast<int>(nudSigFig->Value);


			RefreshValues();
		}

		void FeatureCategoryControl::cmbIntervalSnapping_SelectedIndexChanged(Object ^sender, EventArgs ^e)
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

		void FeatureCategoryControl::btnExclude_Click(Object ^sender, EventArgs ^e)
		{
			_expressionIsExclude = true;
			_expressionDialog->Table = _table;
			_expressionDialog->Expression = _newScheme->EditorSettings.ExcludeExpression;
			_expressionDialog->ShowDialog();

		}

		void FeatureCategoryControl::cmbNormField_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			String ^norm = safe_cast<String^>(cmbNormField->SelectedItem);
			_newScheme->EditorSettings->NormField = norm == "(None)" ? nullptr : norm;
			RefreshValues();
		}

		void FeatureCategoryControl::DisposeObject(bool disposing)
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

		void FeatureCategoryControl::tccColorRange_ColorChanged(Object ^sender, ColorRangeEventArgs ^e)
		{
			if (_ignoreRefresh)
			{
				return;
			}
			FeatureEditorSettings ^settings = _newScheme->EditorSettings;
			settings->StartColor = e->StartColor;
			settings->EndColor = e->EndColor;
			settings->UseColorRange = e->UseColorRange;
			settings->HueShift = e->HueShift;
			settings->HueSatLight = e->HSL;
			featureSizeRangeControl1->UpdateControls();
		}

		void FeatureCategoryControl::pointSizeRangeControl1_SizeRangeChanged(Object ^sender, SizeRangeEventArgs ^e)
		{
			if (_ignoreRefresh)
			{
				return;
			}
			FeatureEditorSettings ^settings = _newScheme->EditorSettings;
			settings->StartSize = e->StartSize;
			settings->EndSize = e->EndSize;
			settings->TemplateSymbolizer = e->Template;
			settings->UseSizeRange = e->UseSizeRange;

		}
	}
}
