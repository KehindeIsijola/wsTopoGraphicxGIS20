#include "RasterSymbolizerDialog.h"
#include "ColorRampDialog.h"
#include "../PropertyDialog.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		RasterSymbolizerDialog::RasterSymbolizerDialog()
		{
			_rasterSymbolizer = gcnew RasterSymbolizer(); // a new symbolizer to hold values
			Configure();
		}

		RasterSymbolizerDialog::RasterSymbolizerDialog(IRasterSymbolizer ^rasterSymbolizer)
		{
			_rasterSymbolizer = rasterSymbolizer;
			Configure();
			if (safe_cast<int>(_rasterSymbolizer->NumberFormat) < 6)
			{
				cmbNumberFormat->SelectedIndex = safe_cast<int>(_rasterSymbolizer->NumberFormat);
			}
		}

		void RasterSymbolizerDialog::Configure()
		{
			_backupCopy = _rasterSymbolizer->Copy();
			InitializeComponent();
			csvEditor->IntializeControl(_rasterSymbolizer->ColorBreaks);
			csvEditor->LayerType = LayerTypes::Raster;
			txtDecimalCount->Text = "0";
			cmbNumberFormat->SelectedIndex = 4;
			cmbGradientStyle->SelectedIndex = 0;
		}

		IRasterSymbolizer ^RasterSymbolizerDialog::RasterSymbolizer::get()
		{
			return _rasterSymbolizer;
		}

		void RasterSymbolizerDialog::RasterSymbolizer::set(IRasterSymbolizer ^value)
		{
			_rasterSymbolizer = value;
			_backupCopy = _rasterSymbolizer->Copy();

			DisplaySymbolizerValues(); // adjust the form properties to match the new symbolizer
		}

		void RasterSymbolizerDialog::OnChangesApplied()
		{
			ChangesApplied(this, gcnew RasterSymbolizerArgs(_rasterSymbolizer));
		}

		void RasterSymbolizerDialog::cmbNumberFormat_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			_rasterSymbolizer->NumberFormat = safe_cast<NumberFormats^>(cmbNumberFormat->SelectedIndex);
			csvEditor->Invalidate();
		}

		void RasterSymbolizerDialog::mnuColorRamp_Click(Object ^sender, EventArgs ^e)
		{
			IRasterSymbolizer ^temp = _rasterSymbolizer->Copy();
			RampColorDialog ^rmpcolor = gcnew RampColorDialog(temp);
			if (rmpcolor->ShowDialog(this) != System::Windows::Forms::DialogResult::OK)
			{
				return;
			}
			_rasterSymbolizer = temp;
			csvEditor->Invalidate();
		}

		void RasterSymbolizerDialog::mnuEqualBreaks_Click(Object ^sender, EventArgs ^e)
		{
			String ^result;
			LogManager::DefaultLogManager::LogInputBox(this, "How many color breaks do you want?", "Enter a Value:", ValidationTypes::PositiveInteger, result);
			int count = Global::GetInteger(result);
			_rasterSymbolizer->CreateRandomBreaks(count);
			csvEditor->Invalidate();
			Focus();
		}

		void RasterSymbolizerDialog::mnuUniqueValues_Click(Object ^sender, EventArgs ^e)
		{
			if (_rasterSymbolizer->Raster == nullptr)
			{
				// log exception  
				LogManager::DefaultLogManager::LogMessageBox(ExceptionMessages::Raster_RasterUndefined, "Invalid Opperation.");
				return;
			}
			int numRows = _rasterSymbolizer->Raster.NumRows;
			int numCols = _rasterSymbolizer->Raster.NumColumns;
			bool notified = false;

			// --------------------------- INTEGER -------------------------------------------
			if (_rasterSymbolizer->Raster->DataType == int::typeid)
			{
				List<int> ^intList = gcnew List<int>();


				IntRaster ^intRaster = dynamic_cast<IntRaster^>(_rasterSymbolizer->Raster);
				if (intRaster == nullptr)
				{
					LogManager::DefaultLogManager::LogMessageBox(ExceptionMessages::Raster_RasterUndefined, "Invalid Opperation.");
					return;
				}
				int intNoData = intRaster->IntNoDataValue;
				for (int row = 0; row < numRows; row++)
				{
					for (int col = 0; col < numCols; col++)
					{
						if (intList->Contains(intRaster->Data[row][col]) == false)
						{
							intList->Add(intRaster->Data[row][col]);
							if (intList->Count > 100 && notified == false)
							{
								if (LogManager::DefaultLogManager::LogMessageBox(MessageStrings::MoreThan100UniqueValues, "Slow Process Alert", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::No)
								{
									return;
								}
								notified = true;
							}
							if (intList->Count > 1000)
							{
								LogManager::DefaultLogManager::LogMessageBox(MessageStrings::TooManyUniqueValues, "Too many values.", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
								return;
							}
						}
					}
				}
				_rasterSymbolizer->ColorBreaks->Clear();
				for each (int value in intList)
				{
					if (value != intNoData)
					{
						IColorCategory ^cb = _rasterSymbolizer->AddColorBreak(value);
						Color rand = Global::RandomTranslucent(_rasterSymbolizer->Opacity);
						cb->LowColor = rand;
						cb->HighColor = rand;
					}
				}
			}
			// --------------------------- Float -------------------------------------------

			if (_rasterSymbolizer->Raster->DataType == float::typeid)
			{
				List<float> ^floatList = gcnew List<float>();


				FloatRaster ^floatRaster = dynamic_cast<FloatRaster^>(_rasterSymbolizer->Raster);
				if (floatRaster == nullptr)
				{
					LogManager::DefaultLogManager::LogMessageBox(ExceptionMessages::Raster_RasterUndefined, "Invalid Opperation.");
					return;
				}
				float floatNoData = floatRaster->FloatNoDataValue;
				for (int row = 0; row < numRows; row++)
				{
					for (int col = 0; col < numCols; col++)
					{
						if (floatList->Contains(floatRaster->Data[row][col]) == false)
						{
							floatList->Add(floatRaster->Data[row][col]);
							if (floatList->Count > 100)
							{
								if (LogManager::DefaultLogManager::LogMessageBox(MessageStrings::MoreThan100UniqueValues, "Slow Process Alert", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::No)
								{
									return;
								}
							}
							if (floatList->Count > 1000)
							{
								LogManager::DefaultLogManager::LogMessageBox(MessageStrings::TooManyUniqueValues, "Too many values.", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
								return;
							}
						}
					}
				}
				_rasterSymbolizer->ColorBreaks->Clear();
				for each (float value in floatList)
				{
					if (value != floatNoData)
					{
						IColorCategory ^cb = _rasterSymbolizer->AddColorBreak(value);
						Color rand = Global::RandomTranslucent(_rasterSymbolizer->Opacity);
						cb->LowColor = rand;
						cb->HighColor = rand;
					}
				}
			}

			// --------------------------- Double -------------------------------------------
			if (_rasterSymbolizer->Raster->DataType == double::typeid)
			{
				List<double> ^doubleList = gcnew List<double>();


				DoubleRaster ^doubleRaster = dynamic_cast<DoubleRaster^>(_rasterSymbolizer->Raster);

				if (doubleRaster == nullptr)
				{
					LogManager::DefaultLogManager::LogMessageBox(ExceptionMessages::Raster_RasterUndefined, "Invalid Opperation.");
					return;
				}
				double doubleNoData = doubleRaster->DoubleNoDataValue;
				for (int row = 0; row < numRows; row++)
				{
					for (int col = 0; col < numCols; col++)
					{
						if (doubleList->Contains(doubleRaster->Data[row][col]) == false)
						{
							doubleList->Add(doubleRaster->Data[row][col]);
							if (doubleList->Count > 100)
							{
								if (LogManager::DefaultLogManager::LogMessageBox(MessageStrings::MoreThan100UniqueValues, "Slow Process Alert", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::No)
								{
									return;
								}
							}
							if (doubleList->Count > 1000)
							{
								LogManager::DefaultLogManager::LogMessageBox(MessageStrings::TooManyUniqueValues, "Too many values.", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
								return;
							}
						}
					}
				}
				_rasterSymbolizer->ColorBreaks->Clear();
				for each (double value in doubleList)
				{
					if (value != doubleNoData)
					{
						IColorCategory ^cb = _rasterSymbolizer->AddColorBreak(value);
						Color rand = Global::RandomTranslucent(_rasterSymbolizer->Opacity);
						cb->LowColor = rand;
						cb->HighColor = rand;
					}
				}
			}
			// --------------------------- Short -------------------------------------------
			if (_rasterSymbolizer->Raster->DataType == short::typeid)
			{
				List<short> ^shortList = gcnew List<short>();
				ShortRaster ^shortRaster = dynamic_cast<ShortRaster^>(_rasterSymbolizer->Raster);
				if (shortRaster == nullptr)
				{
					LogManager::DefaultLogManager::LogMessageBox(ExceptionMessages::Raster_RasterUndefined, "Invalid Opperation.");
					return;
				}
				short shortNoData = shortRaster->ShortNoDataValue;
				for (int row = 0; row < numRows; row++)
				{
					for (int col = 0; col < numCols; col++)
					{
						if (shortList->Contains(shortRaster->Data[row][col]) == false)
						{
							shortList->Add(shortRaster->Data[row][col]);
							if (shortList->Count > 100)
							{
								if (LogManager::DefaultLogManager::LogMessageBox(MessageStrings::MoreThan100UniqueValues, "Slow Process Alert", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::No)
								{
									return;
								}
							}
							if (shortList->Count > 1000)
							{
								LogManager::DefaultLogManager::LogMessageBox(MessageStrings::TooManyUniqueValues, "Too many values.", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
								return;
							}
						}
					}
				}
				_rasterSymbolizer->ColorBreaks->Clear();
				for each (short value in shortList)
				{
					if (value != shortNoData)
					{
						IColorCategory ^cb = _rasterSymbolizer->AddColorBreak(value);
						Color rand = Global::RandomTranslucent(_rasterSymbolizer->Opacity);
						cb->LowColor = rand;
						cb->HighColor = rand;
					}
				}
			}
			csvEditor->Invalidate();
		}

		void RasterSymbolizerDialog::txtOpacity_KeyPress(Object ^sender, KeyPressEventArgs ^e)
		{
			if (!Char::IsNumber(e->KeyChar) && !Char::IsControl(e->KeyChar) && !Char::IsPunctuation(e->KeyChar))
			{
				e->Handled = true;
			}
		}

		void RasterSymbolizerDialog::TryValidateOpacity()
		{
			if (ValidateOpacity())
			{
				// it passed validate, so it is either one or the other
				if (Global::IsFloat(txtOpacity->Text))
				{
					_rasterSymbolizer->Opacity = Global::GetFloat(txtOpacity->Text);
				}
				else
				{
					_rasterSymbolizer->Opacity = float::Parse(txtOpacity->Text);
				}
				int alpha = Convert::ToInt32((255.0F * _rasterSymbolizer->Opacity));
				if (alpha > 255)
				{
					alpha = 255;
				}
				if (alpha < 0)
				{
					alpha = 0;
				}

				for each (IColorCategory ^cb in _rasterSymbolizer->ColorBreaks)
				{
					cb->HighColor = Color::FromArgb(alpha, cb->HighColor);
					cb->LowColor = Color::FromArgb(alpha, cb->LowColor);
				}

				csvEditor->Invalidate();
			}
		}

		void RasterSymbolizerDialog::txtOpacity_Validating(Object ^sender, CancelEventArgs ^e)
		{
			TryValidateOpacity();
		}

		void RasterSymbolizerDialog::txtDecimalCount_Validating(Object ^sender, CancelEventArgs ^e)
		{
			if (ValidateDecimalCount())
			{
				_rasterSymbolizer->DecimalCount = Global::GetInteger(txtDecimalCount->Text);
				csvEditor->Invalidate();
			}
		}

		void RasterSymbolizerDialog::txtDecimalCount_KeyPress(Object ^sender, KeyPressEventArgs ^e)
		{
			// Only allow digits.  No periods etc.
			if (Char::IsDigit(e->KeyChar) != true && Char::IsControl(e->KeyChar) != true)
			{
				e->Handled = true;
			}
		}

		void RasterSymbolizerDialog::csvEditor_StatusUpdated(Object ^sender, EventArgs ^e)
		{
			ShowStatus();
		}

		void RasterSymbolizerDialog::txtDecimalCount_TextChanged(Object ^sender, EventArgs ^e)
		{
			if (ValidateDecimalCount())
			{
				_rasterSymbolizer->DecimalCount = int::Parse(txtDecimalCount->Text);
				csvEditor->Invalidate();
			}
		}

		void RasterSymbolizerDialog::chkComputeHillshade_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			// Only enable the ShadedRelief button if we are using a hillshade
			btnShadedRelief->Enabled = chkComputeHillshade->Checked;

			if (_rasterSymbolizer == nullptr)
			{
				_rasterSymbolizer = gcnew RasterSymbolizer();
			}

			if (_rasterSymbolizer->ShadedRelief == nullptr)
			{
				_rasterSymbolizer->ShadedRelief = gcnew ShadedRelief();
			}

			_rasterSymbolizer->ShadedRelief->IsUsed = chkComputeHillshade->Checked;
			OnDataChanged();
		}

		void RasterSymbolizerDialog::btnShadedRelief_Click(Object ^sender, EventArgs ^e)
		{
			PropertyDialog ^frm = gcnew PropertyDialog();
			IShadedRelief ^newCopy = _rasterSymbolizer->ShadedRelief.Copy();
			frm->PropertyGrid->SelectedObject = newCopy;
			if (frm->ShowDialog(this) != System::Windows::Forms::DialogResult::OK)
			{
				return;
			}
			_rasterSymbolizer->ShadedRelief = newCopy;
			OnDataChanged();
		}

		void RasterSymbolizerDialog::frmRasterSymbolizer_Load(Object ^sender, EventArgs ^e)
		{
			cmbNumberFormat->SelectedIndex = 3; // Auto
			DisplaySymbolizerValues();
		}

		void RasterSymbolizerDialog::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			ApplyChanges();
		}

		void RasterSymbolizerDialog::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			DialogResult = System::Windows::Forms::DialogResult::Cancel;
			_rasterSymbolizer = _backupCopy;
			Close();
		}

		void RasterSymbolizerDialog::btnOK_Click(Object ^sender, EventArgs ^e)
		{
			if (btnApply->Enabled)
			{
				ApplyChanges();
			}
			DialogResult = System::Windows::Forms::DialogResult::OK;
			Close();
		}

		void RasterSymbolizerDialog::csvEditor_DataChanged(Object ^sender, EventArgs ^e)
		{
			OnDataChanged();
		}

		void RasterSymbolizerDialog::cmbGradientStyle_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			_rasterSymbolizer->GradientModel = safe_cast<GradientModels^>(cmbGradientStyle->SelectedIndex);
		}

		void RasterSymbolizerDialog::mnuDeadSea_Click(Object ^sender, EventArgs ^e)
		{
			SetPrebuiltScheme(ColorSchemes::DeadSea);
		}

		void RasterSymbolizerDialog::mnuDesert_Click(Object ^sender, EventArgs ^e)
		{
			SetPrebuiltScheme(ColorSchemes::Desert);
		}

		void RasterSymbolizerDialog::mnuFallLeaves_Click(Object ^sender, EventArgs ^e)
		{
			SetPrebuiltScheme(ColorSchemes::FallLeaves);
		}

		void RasterSymbolizerDialog::mnuGlaciers_Click(Object ^sender, EventArgs ^e)
		{
			SetPrebuiltScheme(ColorSchemes::Glaciers);
		}

		void RasterSymbolizerDialog::mnuHighway_Click(Object ^sender, EventArgs ^e)
		{
			SetPrebuiltScheme(ColorSchemes::Highway);
		}

		void RasterSymbolizerDialog::mnuMeadow_Click(Object ^sender, EventArgs ^e)
		{
			SetPrebuiltScheme(ColorSchemes::Meadow);
		}

		void RasterSymbolizerDialog::mnuSummerMountains_Click(Object ^sender, EventArgs ^e)
		{
			SetPrebuiltScheme(ColorSchemes::Summer_Mountains);
		}

		void RasterSymbolizerDialog::mnuValleyFires_Click(Object ^sender, EventArgs ^e)
		{
			SetPrebuiltScheme(ColorSchemes::Valley_Fires);
		}

		void RasterSymbolizerDialog::tsbAdd_Click(Object ^sender, EventArgs ^e)
		{
			IColorCategory ^cb = gcnew ColorCategory();
			cb->GradientModel = _rasterSymbolizer->GradientModel;
			cb->LowValue = _rasterSymbolizer->Minimum;
			cb->HighValue = _rasterSymbolizer->Maximum;
			cb->LowColor = Color::DarkGray;
			cb->HighColor = Color::WhiteSmoke;
			cb->GradientModel = _rasterSymbolizer->GradientModel;
			cb->NumberFormat = _rasterSymbolizer->NumberFormat;
			cb->DecimalCount = _rasterSymbolizer->DecimalCount;
			_rasterSymbolizer->ColorBreaks->Add(cb);
			csvEditor->Invalidate();
			OnDataChanged();
		}

		void RasterSymbolizerDialog::tsbOpen_Click(Object ^sender, EventArgs ^e)
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = "TopoGraphicxGIS Coloring Schemes (*.mwleg)|*.mwleg";
			ofd->DefaultExt = "mwleg";
			ofd->Multiselect = false;
			if (ofd->ShowDialog(this) != System::Windows::Forms::DialogResult::OK)
			{
				return;
			}
			_rasterSymbolizer->Open(ofd->FileName);
			csvEditor->Invalidate();
			OnDataChanged();
		}

		void RasterSymbolizerDialog::tsbSave_Click(Object ^sender, EventArgs ^e)
		{
			SaveFileDialog ^sfd = gcnew SaveFileDialog();
			sfd->Filter = "TopoGraphicxGIS Coloring Schemes (*.mwleg)|*.mwleg";
			sfd->DefaultExt = "mwleg";
			if (sfd->ShowDialog(this) != System::Windows::Forms::DialogResult::OK)
			{
				return;
			}
			_rasterSymbolizer->Save(sfd->FileName);
		}

		void RasterSymbolizerDialog::tsbRemove_Click(Object ^sender, EventArgs ^e)
		{
			RemoveSelected();
		}

		void RasterSymbolizerDialog::RemoveSelected()
		{
			IList<IColorCategory^> ^colorBreaks = csvEditor->ColorBreaks;
			for (int index = colorBreaks->Count - 1; index >= 0; index--)
			{
				if (colorBreaks[index]->IsSelected)
				{
					colorBreaks->RemoveAt(index);
				}
			}
			csvEditor->ClearSelection();
			csvEditor->Invalidate();
			OnDataChanged();
		}

		void RasterSymbolizerDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void RasterSymbolizerDialog::DisplaySymbolizerValues()
		{
			if (_rasterSymbolizer == nullptr)
			{
				_rasterSymbolizer = gcnew RasterSymbolizer();
			}
			if (_rasterSymbolizer->ShadedRelief == nullptr)
			{
				_rasterSymbolizer->ShadedRelief = gcnew ShadedRelief();
			}
			if (cmbGradientStyle->Items->Contains(_rasterSymbolizer->GradientModel.ToString()))
			{
				cmbGradientStyle->SelectedItem = _rasterSymbolizer->GradientModel;
			}
			else
			{
				cmbGradientStyle->SelectedItem = 0;
			}
			chkComputeHillshade->Checked = _rasterSymbolizer->ShadedRelief.IsUsed;
			csvEditor->ColorBreaks = _rasterSymbolizer->ColorBreaks;
		}

		void RasterSymbolizerDialog::ApplyChanges()
		{
			if (_rasterSymbolizer->ShadedRelief.IsUsed)
			{
				if (_rasterSymbolizer->ShadedRelief.HasChanged || _rasterSymbolizer->HillShade == nullptr)
				{
					_rasterSymbolizer->CreateHillShade(mwStatusStrip1);
				}
			}
			if (_rasterSymbolizer->ColorSchemeHasChanged)
			{
				_rasterSymbolizer->ParentLayer.WriteBitmap(mwStatusStrip1);
			}
			_backupCopy = _rasterSymbolizer->Copy();
			OnChangesApplied();
			btnApply->Enabled = false;
		}

		void RasterSymbolizerDialog::OnDataChanged()
		{
			btnApply->Enabled = true;
		}

		void RasterSymbolizerDialog::SetPrebuiltScheme(ColorSchemes ^scheme)
		{
			_rasterSymbolizer->ColorScheme = scheme;
			csvEditor->Refresh();
			OnDataChanged();
		}

		void RasterSymbolizerDialog::ShowStatus()
		{
			bool hasError = false;
			if (txtDecimalCount->Tag != nullptr)
			{
				if (safe_cast<String^>(txtDecimalCount->Tag) == "Error")
				{
					hasError = true;
				}
			}
			if (txtOpacity->Tag != nullptr)
			{
				if (safe_cast<String^>(txtOpacity->Tag) == "Error")
				{
					hasError = true;
				}
			}
			if (csvEditor->HasErrors)
			{
				hasError = true;
			}
			if (hasError)
			{
				btnApply->Enabled = false;
				btnOK->Enabled = false;
				statusText->Text = "Error.  Mouse over red items.";
			}
			else
			{
				btnApply->Enabled = true;
				btnOK->Enabled = true;
				statusText->Text = "Ready.";
			}
		}

		bool RasterSymbolizerDialog::ValidateOpacity()
		{
			float val;
			bool hasError = false;

			if (Global::IsFloat(txtOpacity->Text) == false)
			{
				if (float::TryParse(txtOpacity->Text, val) == false)
				{
					hasError = true;
				}
				else if (val < 0 || val > 1)
				{
					hasError = true;
				}
			}
			else
			{
				val = Global::GetFloat(txtDecimalCount->Text);
				if (val < 0 || val > 1)
				{
					hasError = true;
				}
			}
			if (hasError)
			{
				ttInfo->SetToolTip(txtOpacity, MessageStrings::OpacityInvalid);
				txtOpacity->Tag = "Error";
				txtOpacity->BackColor = Color::Salmon;
			}
			else
			{
				ttInfo->SetToolTip(txtOpacity, MessageStrings::Opacity);
				txtOpacity->Tag = nullptr;
				txtOpacity->BackColor = Color::White;
			}
			ShowStatus();
			return !hasError;
		}

		bool RasterSymbolizerDialog::ValidateDecimalCount()
		{
			bool hasError = false;

			if (Global::IsInteger(txtDecimalCount->Text) == false)
			{
				hasError = true;
			}
			else
			{
				int val = Global::GetInteger(txtDecimalCount->Text);
				if (val < 0 || val > 15)
				{
					hasError = true;
				}
			}
			if (hasError)
			{
				ttInfo->SetToolTip(txtDecimalCount, MessageStrings::DecimalCountInvalid);
				txtDecimalCount->Tag = "Error";
				txtDecimalCount->BackColor = Color::Salmon;
			}
			else
			{
				ttInfo->SetToolTip(txtDecimalCount, MessageStrings::DecimalCount);
				txtDecimalCount->Tag = nullptr;
				txtDecimalCount->BackColor = Color::White;
			}
			ShowStatus();
			return !hasError;
		}

		void RasterSymbolizerDialog::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(RasterSymbolizerDialog::typeid);
			this->btnOK = gcnew System::Windows::Forms::Button();
			this->btnApply = gcnew System::Windows::Forms::Button();
			this->pnlHeader = gcnew System::Windows::Forms::Panel();
			this->chkDrapeLayers = gcnew System::Windows::Forms::CheckBox();
			this->txtOpacity = gcnew System::Windows::Forms::TextBox();
			this->lblOpacity = gcnew System::Windows::Forms::Label();
			this->txtDecimalCount = gcnew System::Windows::Forms::TextBox();
			this->lblDecimalCount = gcnew System::Windows::Forms::Label();
			this->btnShadedRelief = gcnew System::Windows::Forms::Button();
			this->cmbNumberFormat = gcnew System::Windows::Forms::ComboBox();
			this->lblNumberFormat = gcnew System::Windows::Forms::Label();
			this->cmbGradientStyle = gcnew System::Windows::Forms::ComboBox();
			this->lblGradient = gcnew System::Windows::Forms::Label();
			this->btnClassify = gcnew System::Windows::Forms::Button();
			this->chkComputeHillshade = gcnew System::Windows::Forms::CheckBox();
			this->tsbMinus = gcnew System::Windows::Forms::ToolStrip();
			this->tsbOpen = gcnew System::Windows::Forms::ToolStripButton();
			this->tsbSave = gcnew System::Windows::Forms::ToolStripButton();
			this->tsbAdd = gcnew System::Windows::Forms::ToolStripButton();
			this->tsbRemove = gcnew System::Windows::Forms::ToolStripButton();
			this->tsbWizard = gcnew System::Windows::Forms::ToolStripSplitButton();
			this->mnuColorRamp = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuEqualBreaks = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuUniqueValues = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuPredefined = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuDeadSea = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuDesert = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuFallLeaves = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuGlaciers = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuHighway = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuMeadow = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuSummerMountains = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuValleyFires = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->pnlFooter = gcnew System::Windows::Forms::Panel();
			this->mwStatusStrip1 = gcnew TopoGraphicxGIS::Components->mwStatusStrip();
			this->statusText = gcnew System::Windows::Forms::ToolStripStatusLabel();
			this->statusProgressBar = gcnew System::Windows::Forms::ToolStripProgressBar();
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->pnlColorBreakEditor = gcnew System::Windows::Forms::Panel();
			this->csvEditor = gcnew TopoGraphicxGIS::Components->ColorBreakViewer();
			this->ttInfo = gcnew System::Windows::Forms::ToolTip(this->components);
			this->chkSmooth = gcnew System::Windows::Forms::CheckBox();
			this->pnlHeader->SuspendLayout();
			this->tsbMinus->SuspendLayout();
			this->pnlFooter->SuspendLayout();
			this->mwStatusStrip1->SuspendLayout();
			this->pnlColorBreakEditor->SuspendLayout();
			this->csvEditor->SuspendLayout();
			this->SuspendLayout();
			// 
			// btnOK
			// 
			this->btnOK->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOK->Location = System::Drawing::Point(295, 4);
			this->btnOK->Name = "btnOK";
			this->btnOK->Size = System::Drawing::Size(60, 23);
			this->btnOK->TabIndex = 8;
			this->btnOK->Text = "&OK";
			this->btnOK->UseVisualStyleBackColor = true;
			this->btnOK->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::btnOK_Click);
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->Location = System::Drawing::Point(219, 4);
			this->btnApply->Name = "btnApply";
			this->btnApply->Size = System::Drawing::Size(70, 23);
			this->btnApply->TabIndex = 7;
			this->btnApply->Text = "&Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::btnApply_Click);
			// 
			// pnlHeader
			// 
			this->pnlHeader->Controls->Add(this->chkSmooth);
			this->pnlHeader->Controls->Add(this->chkDrapeLayers);
			this->pnlHeader->Controls->Add(this->txtOpacity);
			this->pnlHeader->Controls->Add(this->lblOpacity);
			this->pnlHeader->Controls->Add(this->txtDecimalCount);
			this->pnlHeader->Controls->Add(this->lblDecimalCount);
			this->pnlHeader->Controls->Add(this->btnShadedRelief);
			this->pnlHeader->Controls->Add(this->cmbNumberFormat);
			this->pnlHeader->Controls->Add(this->lblNumberFormat);
			this->pnlHeader->Controls->Add(this->cmbGradientStyle);
			this->pnlHeader->Controls->Add(this->lblGradient);
			this->pnlHeader->Controls->Add(this->btnClassify);
			this->pnlHeader->Controls->Add(this->chkComputeHillshade);
			this->pnlHeader->Controls->Add(this->tsbMinus);
			this->pnlHeader->Dock = System::Windows::Forms::DockStyle::Top;
			this->pnlHeader->Location = System::Drawing::Point(0, 0);
			this->pnlHeader->Name = "pnlHeader";
			this->pnlHeader->Size = System::Drawing::Size(362, 187);
			this->pnlHeader->TabIndex = 3;
			this->pnlHeader->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::pnlHeader_Click);
			// 
			// chkDrapeLayers
			// 
			this->chkDrapeLayers->AutoSize = true;
			this->chkDrapeLayers->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->chkDrapeLayers->Location = System::Drawing::Point(15, 150);
			this->chkDrapeLayers->Name = "chkDrapeLayers";
			this->chkDrapeLayers->Size = System::Drawing::Size(183, 17);
			this->chkDrapeLayers->TabIndex = 10;
			this->chkDrapeLayers->Text = "Drape Visible Vector Layers";
			this->chkDrapeLayers->UseVisualStyleBackColor = true;
			this->chkDrapeLayers->CheckedChanged += gcnew System::EventHandler(this, &RasterSymbolizerDialog::chkDrapeLayers_CheckedChanged);
			// 
			// txtOpacity
			// 
			this->txtOpacity->Location = System::Drawing::Point(72, 114);
			this->txtOpacity->Name = "txtOpacity";
			this->txtOpacity->Size = System::Drawing::Size(79, 20);
			this->txtOpacity->TabIndex = 9;
			this->ttInfo->SetToolTip(this->txtOpacity, "Specifies transparency as a floating point decimal range of values between 0 and " + "1");
			this->txtOpacity->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &RasterSymbolizerDialog::txtOpacity_KeyPress);
			this->txtOpacity->Validating += gcnew System::ComponentModel::CancelEventHandler(this, &RasterSymbolizerDialog::txtOpacity_Validating);
			// 
			// lblOpacity
			// 
			this->lblOpacity->AutoSize = true;
			this->lblOpacity->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblOpacity->Location = System::Drawing::Point(12, 117);
			this->lblOpacity->Name = "lblOpacity";
			this->lblOpacity->Size = System::Drawing::Size(54, 13);
			this->lblOpacity->TabIndex = 8;
			this->lblOpacity->Text = "Opacity:";
			// 
			// txtDecimalCount
			// 
			this->txtDecimalCount->Location = System::Drawing::Point(290, 114);
			this->txtDecimalCount->Name = "txtDecimalCount";
			this->txtDecimalCount->Size = System::Drawing::Size(52, 20);
			this->txtDecimalCount->TabIndex = 7;
			this->ttInfo->SetToolTip(this->txtDecimalCount, "The number of digits after the decimal.");
			this->txtDecimalCount->TextChanged += gcnew System::EventHandler(this, &RasterSymbolizerDialog::txtDecimalCount_TextChanged);
			this->txtDecimalCount->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &RasterSymbolizerDialog::txtDecimalCount_KeyPress);
			this->txtDecimalCount->Validating += gcnew System::ComponentModel::CancelEventHandler(this, &RasterSymbolizerDialog::txtDecimalCount_Validating);
			// 
			// lblDecimalCount
			// 
			this->lblDecimalCount->AutoSize = true;
			this->lblDecimalCount->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblDecimalCount->Location = System::Drawing::Point(191, 117);
			this->lblDecimalCount->Name = "lblDecimalCount";
			this->lblDecimalCount->Size = System::Drawing::Size(93, 13);
			this->lblDecimalCount->TabIndex = 6;
			this->lblDecimalCount->Text = "Decimal Count:";
			// 
			// btnShadedRelief
			// 
			this->btnShadedRelief->Location = System::Drawing::Point(157, 30);
			this->btnShadedRelief->Name = "btnShadedRelief";
			this->btnShadedRelief->Size = System::Drawing::Size(190, 23);
			this->btnShadedRelief->TabIndex = 2;
			this->btnShadedRelief->Text = "Edit &Shaded Relief";
			this->ttInfo->SetToolTip(this->btnShadedRelief, "Detailed control of shading applied to a texture.");
			this->btnShadedRelief->UseVisualStyleBackColor = true;
			this->btnShadedRelief->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::btnShadedRelief_Click);
			// 
			// cmbNumberFormat
			// 
			this->cmbNumberFormat->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbNumberFormat->FormattingEnabled = true;
			this->cmbNumberFormat->Items->AddRange(gcnew array<System::Object^>(6) {"Currency", "Exponential", "Fixed Digit", "General", "Number", "Percent"});
			this->cmbNumberFormat->Location = System::Drawing::Point(157, 88);
			this->cmbNumberFormat->Name = "cmbNumberFormat";
			this->cmbNumberFormat->Size = System::Drawing::Size(190, 21);
			this->cmbNumberFormat->TabIndex = 5;
			this->ttInfo->SetToolTip(this->cmbNumberFormat, "Describes how the values are converted to strings.");
			this->cmbNumberFormat->SelectedIndexChanged += gcnew System::EventHandler(this, &RasterSymbolizerDialog::cmbNumberFormat_SelectedIndexChanged);
			// 
			// lblNumberFormat
			// 
			this->lblNumberFormat->AutoSize = true;
			this->lblNumberFormat->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblNumberFormat->Location = System::Drawing::Point(59, 91);
			this->lblNumberFormat->Name = "lblNumberFormat";
			this->lblNumberFormat->Size = System::Drawing::Size(96, 13);
			this->lblNumberFormat->TabIndex = 5;
			this->lblNumberFormat->Text = "Number Format:";
			// 
			// cmbGradientStyle
			// 
			this->cmbGradientStyle->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbGradientStyle->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->cmbGradientStyle->FormattingEnabled = true;
			this->cmbGradientStyle->Items->AddRange(gcnew array<System::Object^>(3) {"Linear", "Logorithmic", "Exponential"});
			this->cmbGradientStyle->Location = System::Drawing::Point(157, 61);
			this->cmbGradientStyle->Name = "cmbGradientStyle";
			this->cmbGradientStyle->Size = System::Drawing::Size(190, 21);
			this->cmbGradientStyle->TabIndex = 4;
			this->ttInfo->SetToolTip(this->cmbGradientStyle, "Describes how to ramp the color range on each break.");
			this->cmbGradientStyle->SelectedIndexChanged += gcnew System::EventHandler(this, &RasterSymbolizerDialog::cmbGradientStyle_SelectedIndexChanged);
			// 
			// lblGradient
			// 
			this->lblGradient->AutoSize = true;
			this->lblGradient->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblGradient->Location = System::Drawing::Point(12, 64);
			this->lblGradient->Name = "lblGradient";
			this->lblGradient->Size = System::Drawing::Size(143, 13);
			this->lblGradient->TabIndex = 3;
			this->lblGradient->Text = "Bi-Value Color Gradient:";
			// 
			// btnClassify
			// 
			this->btnClassify->Location = System::Drawing::Point(272, 3);
			this->btnClassify->Name = "btnClassify";
			this->btnClassify->Size = System::Drawing::Size(75, 23);
			this->btnClassify->TabIndex = 3;
			this->btnClassify->Text = "C&lassify";
			this->ttInfo->SetToolTip(this->btnClassify, "Advanced Classification");
			this->btnClassify->UseVisualStyleBackColor = true;
			// 
			// chkComputeHillshade
			// 
			this->chkComputeHillshade->AutoSize = true;
			this->chkComputeHillshade->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->chkComputeHillshade->Location = System::Drawing::Point(20, 34);
			this->chkComputeHillshade->Name = "chkComputeHillshade";
			this->chkComputeHillshade->Size = System::Drawing::Size(131, 17);
			this->chkComputeHillshade->TabIndex = 1;
			this->chkComputeHillshade->Text = "Compute &Hillshade";
			this->ttInfo->SetToolTip(this->chkComputeHillshade, "If checked, the texture is shaded as though the data were elevation values.");
			this->chkComputeHillshade->UseVisualStyleBackColor = true;
			this->chkComputeHillshade->CheckedChanged += gcnew System::EventHandler(this, &RasterSymbolizerDialog::chkComputeHillshade_CheckedChanged);
			// 
			// tsbMinus
			// 
			this->tsbMinus->Items->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(5) {this->tsbOpen, this->tsbSave, this->tsbAdd, this->tsbRemove, this->tsbWizard});
			this->tsbMinus->Location = System::Drawing::Point(0, 0);
			this->tsbMinus->Name = "tsbMinus";
			this->tsbMinus->Size = System::Drawing::Size(362, 25);
			this->tsbMinus->TabIndex = 0;
			this->tsbMinus->Text = "toolStrip1";
			// 
			// tsbOpen
			// 
			this->tsbOpen->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbOpen->Image = (safe_cast<System::Drawing::Image^>(resources->GetObject("tsbOpen.Image")));
			this->tsbOpen->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbOpen->Name = "tsbOpen";
			this->tsbOpen->Size = System::Drawing::Size(23, 22);
			this->tsbOpen->ToolTipText = "Open";
			this->tsbOpen->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::tsbOpen_Click);
			// 
			// tsbSave
			// 
			this->tsbSave->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbSave->Image = (safe_cast<System::Drawing::Image^>(resources->GetObject("tsbSave.Image")));
			this->tsbSave->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbSave->Name = "tsbSave";
			this->tsbSave->Size = System::Drawing::Size(23, 22);
			this->tsbSave->ToolTipText = "Save";
			this->tsbSave->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::tsbSave_Click);
			// 
			// tsbAdd
			// 
			this->tsbAdd->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbAdd->Image = (safe_cast<System::Drawing::Image^>(resources->GetObject("tsbAdd.Image")));
			this->tsbAdd->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbAdd->Name = "tsbAdd";
			this->tsbAdd->Size = System::Drawing::Size(23, 22);
			this->tsbAdd->Text = "toolStripButton1";
			this->tsbAdd->ToolTipText = "Add";
			this->tsbAdd->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::tsbAdd_Click);
			// 
			// tsbRemove
			// 
			this->tsbRemove->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbRemove->Image = (safe_cast<System::Drawing::Image^>(resources->GetObject("tsbRemove.Image")));
			this->tsbRemove->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbRemove->Name = "tsbRemove";
			this->tsbRemove->Size = System::Drawing::Size(23, 22);
			this->tsbRemove->ToolTipText = "Remove";
			this->tsbRemove->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::tsbRemove_Click);
			// 
			// tsbWizard
			// 
			this->tsbWizard->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbWizard->DropDownItems->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(4) {this->mnuColorRamp, this->mnuEqualBreaks, this->mnuUniqueValues, this->mnuPredefined});
			this->tsbWizard->Image = (safe_cast<System::Drawing::Image^>(resources->GetObject("tsbWizard.Image")));
			this->tsbWizard->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbWizard->Name = "tsbWizard";
			this->tsbWizard->Size = System::Drawing::Size(32, 22);
			this->tsbWizard->ToolTipText = "Wizard";
			// 
			// mnuColorRamp
			// 
			this->mnuColorRamp->Name = "mnuColorRamp";
			this->mnuColorRamp->Size = System::Drawing::Size(149, 22);
			this->mnuColorRamp->Text = "&Color Ramp";
			this->mnuColorRamp->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::mnuColorRamp_Click);
			// 
			// mnuEqualBreaks
			// 
			this->mnuEqualBreaks->Name = "mnuEqualBreaks";
			this->mnuEqualBreaks->Size = System::Drawing::Size(149, 22);
			this->mnuEqualBreaks->Text = "&Equal Breaks";
			this->mnuEqualBreaks->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::mnuEqualBreaks_Click);
			// 
			// mnuUniqueValues
			// 
			this->mnuUniqueValues->Name = "mnuUniqueValues";
			this->mnuUniqueValues->Size = System::Drawing::Size(149, 22);
			this->mnuUniqueValues->Text = "&Unique Values";
			this->mnuUniqueValues->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::mnuUniqueValues_Click);
			// 
			// mnuPredefined
			// 
			this->mnuPredefined->DropDownItems->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(8) {this->mnuDeadSea, this->mnuDesert, this->mnuFallLeaves, this->mnuGlaciers, this->mnuHighway, this->mnuMeadow, this->mnuSummerMountains, this->mnuValleyFires});
			this->mnuPredefined->Name = "mnuPredefined";
			this->mnuPredefined->Size = System::Drawing::Size(149, 22);
			this->mnuPredefined->Text = "&Pre-defined";
			// 
			// mnuDeadSea
			// 
			this->mnuDeadSea->Name = "mnuDeadSea";
			this->mnuDeadSea->Size = System::Drawing::Size(179, 22);
			this->mnuDeadSea->Text = "&Dead Sea";
			this->mnuDeadSea->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::mnuDeadSea_Click);
			// 
			// mnuDesert
			// 
			this->mnuDesert->Name = "mnuDesert";
			this->mnuDesert->Size = System::Drawing::Size(179, 22);
			this->mnuDesert->Text = "D&esert";
			this->mnuDesert->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::mnuDesert_Click);
			// 
			// mnuFallLeaves
			// 
			this->mnuFallLeaves->Name = "mnuFallLeaves";
			this->mnuFallLeaves->Size = System::Drawing::Size(179, 22);
			this->mnuFallLeaves->Text = "&Fall Leaves";
			this->mnuFallLeaves->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::mnuFallLeaves_Click);
			// 
			// mnuGlaciers
			// 
			this->mnuGlaciers->Name = "mnuGlaciers";
			this->mnuGlaciers->Size = System::Drawing::Size(179, 22);
			this->mnuGlaciers->Text = "&Glaciers";
			this->mnuGlaciers->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::mnuGlaciers_Click);
			// 
			// mnuHighway
			// 
			this->mnuHighway->Name = "mnuHighway";
			this->mnuHighway->Size = System::Drawing::Size(179, 22);
			this->mnuHighway->Text = "&Highway";
			this->mnuHighway->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::mnuHighway_Click);
			// 
			// mnuMeadow
			// 
			this->mnuMeadow->Name = "mnuMeadow";
			this->mnuMeadow->Size = System::Drawing::Size(179, 22);
			this->mnuMeadow->Text = "&Meadow";
			this->mnuMeadow->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::mnuMeadow_Click);
			// 
			// mnuSummerMountains
			// 
			this->mnuSummerMountains->Name = "mnuSummerMountains";
			this->mnuSummerMountains->Size = System::Drawing::Size(179, 22);
			this->mnuSummerMountains->Text = "&Summer Mountains";
			this->mnuSummerMountains->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::mnuSummerMountains_Click);
			// 
			// mnuValleyFires
			// 
			this->mnuValleyFires->Name = "mnuValleyFires";
			this->mnuValleyFires->Size = System::Drawing::Size(179, 22);
			this->mnuValleyFires->Text = "&Valley Fires";
			this->mnuValleyFires->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::mnuValleyFires_Click);
			// 
			// pnlFooter
			// 
			this->pnlFooter->Controls->Add(this->mwStatusStrip1);
			this->pnlFooter->Controls->Add(this->btnCancel);
			this->pnlFooter->Controls->Add(this->btnApply);
			this->pnlFooter->Controls->Add(this->btnOK);
			this->pnlFooter->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->pnlFooter->Location = System::Drawing::Point(0, 531);
			this->pnlFooter->Name = "pnlFooter";
			this->pnlFooter->Size = System::Drawing::Size(362, 52);
			this->pnlFooter->TabIndex = 4;
			this->pnlFooter->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::pnlFooter_Click);
			// 
			// mwStatusStrip1
			// 
			this->mwStatusStrip1->Items->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(2) {this->statusText, this->statusProgressBar});
			this->mwStatusStrip1->Location = System::Drawing::Point(0, 30);
			this->mwStatusStrip1->Name = "mwStatusStrip1";
			this->mwStatusStrip1->Size = System::Drawing::Size(362, 22);
			this->mwStatusStrip1->TabIndex = 9;
			this->mwStatusStrip1->Text = "mwStatusStrip1";
			// 
			// statusText
			// 
			this->statusText->Name = "statusText";
			this->statusText->Size = System::Drawing::Size(245, 17);
			this->statusText->Spring = true;
			this->statusText->Text = "Ready.";
			this->statusText->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// statusProgressBar
			// 
			this->statusProgressBar->Name = "statusProgressBar";
			this->statusProgressBar->Size = System::Drawing::Size(100, 16);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
			this->btnCancel->Location = System::Drawing::Point(3, 4);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 6;
			this->btnCancel->Text = "&Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &RasterSymbolizerDialog::btnCancel_Click);
			// 
			// pnlColorBreakEditor
			// 
			this->pnlColorBreakEditor->Controls->Add(this->csvEditor);
			this->pnlColorBreakEditor->Dock = System::Windows::Forms::DockStyle::Fill;
			this->pnlColorBreakEditor->Location = System::Drawing::Point(0, 187);
			this->pnlColorBreakEditor->Name = "pnlColorBreakEditor";
			this->pnlColorBreakEditor->Size = System::Drawing::Size(362, 344);
			this->pnlColorBreakEditor->TabIndex = 5;
			// 
			// csvEditor
			// 
			// 
			// csvEditor.ColorPanel
			// 
			this->csvEditor->ColorPanel->ContentStyle = TopoGraphicxGIS::Components->ColorPanelStyle.Colors;
			this->csvEditor->ColorPanel->Dock = System::Windows::Forms::DockStyle::Left;
			this->csvEditor->ColorPanel->ErrorColor = System::Drawing::Color::Salmon;
			this->csvEditor->ColorPanel->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->csvEditor->ColorPanel->HasErrors = false;
			this->csvEditor->ColorPanel->HighlightColor = System::Drawing::SystemColors::Highlight;
			this->csvEditor->ColorPanel->HighlightTextColor = System::Drawing::SystemColors::HighlightText;
			this->csvEditor->ColorPanel->HorizontalAlignment = System::Windows::Forms::HorizontalAlignment::Left;
			this->csvEditor->ColorPanel->ItemSpacing = 2;
			this->csvEditor->ColorPanel->Location = System::Drawing::Point(0, 30);
			this->csvEditor->ColorPanel->Margin = System::Windows::Forms::Padding(3, 0, 3, 0);
			this->csvEditor->ColorPanel->Name = "ColorPanel";
			this->csvEditor->ColorPanel->Padding = System::Windows::Forms::Padding(3, 0, 3, 0);
			this->csvEditor->ColorPanel->Size = System::Drawing::Size(64, 314);
			this->csvEditor->ColorPanel->StartIndex = 0;
			this->csvEditor->ColorPanel->TabIndex = 13;
			this->csvEditor->Dock = System::Windows::Forms::DockStyle::Fill;
			this->csvEditor->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->csvEditor->HeaderBackgroundColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(224)))), (safe_cast<int>((safe_cast<System::Byte>(224)))), (safe_cast<int>((safe_cast<System::Byte>(224)))));
			this->csvEditor->HeaderBorderVisible = true;
			this->csvEditor->HeaderFont = gcnew System::Drawing::Font("Segoe UI", 11.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->csvEditor->HeaderForeColor = System::Drawing::Color::Black;
			this->csvEditor->HeaderTextAlignment = System::Windows::Forms::HorizontalAlignment::Center;
			this->csvEditor->HighlightColor = System::Drawing::SystemColors::Highlight;
			this->csvEditor->HighlightTextColor = System::Drawing::SystemColors::HighlightText;
			this->csvEditor->ItemHeight = 19;
			this->csvEditor->ItemSpacing = 2;
			this->csvEditor->Location = System::Drawing::Point(0, 0);
			this->csvEditor->Margin = System::Windows::Forms::Padding(5);
			this->csvEditor->Name = "csvEditor";
			this->csvEditor->ScrollBarWidth = 17;
			this->csvEditor->Size = System::Drawing::Size(362, 344);
			this->csvEditor->TabIndex = 0;
			this->csvEditor->TextAlignment = System::Windows::Forms::HorizontalAlignment::Left;
			// 
			// csvEditor.TextPanel
			// 
			this->csvEditor->TextPanel->BackColor = System::Drawing::SystemColors::ControlLightLight;
			this->csvEditor->TextPanel->ContentStyle = TopoGraphicxGIS::Components->ColorPanelStyle.Captions;
			this->csvEditor->TextPanel->Dock = System::Windows::Forms::DockStyle::Fill;
			this->csvEditor->TextPanel->ErrorColor = System::Drawing::Color::Salmon;
			this->csvEditor->TextPanel->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->csvEditor->TextPanel->HasErrors = false;
			this->csvEditor->TextPanel->HighlightColor = System::Drawing::SystemColors::Highlight;
			this->csvEditor->TextPanel->HighlightTextColor = System::Drawing::SystemColors::HighlightText;
			this->csvEditor->TextPanel->HorizontalAlignment = System::Windows::Forms::HorizontalAlignment::Center;
			this->csvEditor->TextPanel->ItemSpacing = 2;
			this->csvEditor->TextPanel->Location = System::Drawing::Point(149, 0);
			this->csvEditor->TextPanel->Margin = System::Windows::Forms::Padding(5);
			this->csvEditor->TextPanel->Name = "TextPanel";
			this->csvEditor->TextPanel->Size = System::Drawing::Size(149, 314);
			this->csvEditor->TextPanel->StartIndex = 0;
			this->csvEditor->TextPanel->TabIndex = 15;
			this->ttInfo->SetToolTip(this->csvEditor, "Lists individual color breaks.");
			// 
			// csvEditor.ValuePanel
			// 
			this->csvEditor->ValuePanel->BackColor = System::Drawing::SystemColors::ControlLightLight;
			this->csvEditor->ValuePanel->ContentStyle = TopoGraphicxGIS::Components->ColorPanelStyle->Values;
			this->csvEditor->ValuePanel->Dock = System::Windows::Forms::DockStyle::Left;
			this->csvEditor->ValuePanel->ErrorColor = System::Drawing::Color::Salmon;
			this->csvEditor->ValuePanel->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->csvEditor->ValuePanel->HasErrors = false;
			this->csvEditor->ValuePanel->HighlightColor = System::Drawing::SystemColors::Highlight;
			this->csvEditor->ValuePanel->HighlightTextColor = System::Drawing::SystemColors::HighlightText;
			this->csvEditor->ValuePanel->HorizontalAlignment = System::Windows::Forms::HorizontalAlignment::Center;
			this->csvEditor->ValuePanel->ItemSpacing = 2;
			this->csvEditor->ValuePanel->Location = System::Drawing::Point(0, 0);
			this->csvEditor->ValuePanel->Margin = System::Windows::Forms::Padding(5);
			this->csvEditor->ValuePanel->Name = "ValuePanel";
			this->csvEditor->ValuePanel->Size = System::Drawing::Size(149, 314);
			this->csvEditor->ValuePanel->StartIndex = 0;
			this->csvEditor->ValuePanel->TabIndex = 14;
			this->csvEditor->StatusUpdated += gcnew System::EventHandler(this, &RasterSymbolizerDialog::csvEditor_StatusUpdated);
			this->csvEditor->DataChanged += gcnew System::EventHandler(this, &RasterSymbolizerDialog::csvEditor_DataChanged);
			// 
			// chkSmooth
			// 
			this->chkSmooth->AutoSize = true;
			this->chkSmooth->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->chkSmooth->Location = System::Drawing::Point(260, 150);
			this->chkSmooth->Name = "chkSmooth";
			this->chkSmooth->Size = System::Drawing::Size(82, 17);
			this->chkSmooth->TabIndex = 11;
			this->chkSmooth->Text = "Smoothed";
			this->chkSmooth->UseVisualStyleBackColor = true;
			this->chkSmooth->CheckedChanged += gcnew System::EventHandler(this, &RasterSymbolizerDialog::chkSmooth_CheckedChanged);
			// 
			// frmRasterSymbolizer
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(362, 583);
			this->Controls->Add(this->pnlColorBreakEditor);
			this->Controls->Add(this->pnlFooter);
			this->Controls->Add(this->pnlHeader);
			this->Icon = (safe_cast<System::Drawing::Icon^>(resources->GetObject("$this.Icon")));
			this->Name = "frmRasterSymbolizer";
			this->Text = "Color Scheme Editor";
			this->Load += gcnew System::EventHandler(this, &RasterSymbolizerDialog::frmRasterSymbolizer_Load);
			this->pnlHeader->ResumeLayout(false);
			this->pnlHeader->PerformLayout();
			this->tsbMinus->ResumeLayout(false);
			this->tsbMinus->PerformLayout();
			this->pnlFooter->ResumeLayout(false);
			this->pnlFooter->PerformLayout();
			this->mwStatusStrip1->ResumeLayout(false);
			this->mwStatusStrip1->PerformLayout();
			this->pnlColorBreakEditor->ResumeLayout(false);
			this->csvEditor->ResumeLayout(false);
			this->ResumeLayout(false);
		}

		void RasterSymbolizerDialog::pnlFooter_Click(Object ^sender, EventArgs ^e)
		{
			TryValidateOpacity();
		}

		void RasterSymbolizerDialog::pnlHeader_Click(Object ^sender, EventArgs ^e)
		{
			TryValidateOpacity();
		}

		void RasterSymbolizerDialog::chkDrapeLayers_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_rasterSymbolizer->DrapeVectorLayers = chkDrapeLayers->Checked;
			btnApply->Enabled = true;
		}

		void RasterSymbolizerDialog::chkSmooth_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_rasterSymbolizer->IsSmoothed = chkSmooth->Checked;
			btnApply->Enabled = true;
		}
	}
}
