//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "RasterSymbolizerDialog.h"
#include "ColorRampDialog.h"
#include "../PropertyDialog.h"

using namespace MapWindow::Components;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Main;
namespace MapWindow
{
	namespace Forms
	{

		RasterSymbolizerDialog::RasterSymbolizerDialog()
		{
			_rasterSymbolizer = new RasterSymbolizer(); // a new symbolizer to hold values
			Configure();
		}

		RasterSymbolizerDialog::RasterSymbolizerDialog(IRasterSymbolizer *rasterSymbolizer)
		{
			_rasterSymbolizer = rasterSymbolizer;
			Configure();
			if (static_cast<int>(_rasterSymbolizer->NumberFormat) < 6)
			{
				cmbNumberFormat->SelectedIndex = static_cast<int>(_rasterSymbolizer->NumberFormat);
			}
		}

		void RasterSymbolizerDialog::Configure()
		{
			_backupCopy = _rasterSymbolizer->Copy();
			InitializeComponent();
			csvEditor->IntializeControl(_rasterSymbolizer->ColorBreaks);
			csvEditor->LayerType = LayerTypes::Raster;
			txtDecimalCount->Text = L"0";
			cmbNumberFormat->SelectedIndex = 4;
			cmbGradientStyle->SelectedIndex = 0;
		}

		IRasterSymbolizer *RasterSymbolizerDialog::getRasterSymbolizer() const
		{
			return _rasterSymbolizer;
		}

		void RasterSymbolizerDialog::setRasterSymbolizer(IRasterSymbolizer *value)
		{
			_rasterSymbolizer = value;
			_backupCopy = _rasterSymbolizer->Copy();

			DisplaySymbolizerValues(); // adjust the form properties to match the new symbolizer
		}

		void RasterSymbolizerDialog::OnChangesApplied()
		{
			if (ChangesApplied != nullptr)
			{
				for (auto listener : ChangesApplied->listeners())
				{
					listener(this, new RasterSymbolizerArgs(_rasterSymbolizer));
				}
			}
		}

		void RasterSymbolizerDialog::cmbNumberFormat_SelectedIndexChanged(std::any sender, EventArgs *e)
		{
			_rasterSymbolizer->NumberFormat = static_cast<NumberFormats*>(cmbNumberFormat->SelectedIndex);
			csvEditor->Invalidate();
		}

		void RasterSymbolizerDialog::mnuColorRamp_Click(std::any sender, EventArgs *e)
		{
			IRasterSymbolizer *temp = _rasterSymbolizer->Copy();
			RampColorDialog *rmpcolor = new RampColorDialog(temp);
			if (rmpcolor->ShowDialog(this) != System::Windows::Forms::DialogResult::OK)
			{
				return;
			}
			_rasterSymbolizer = temp;
			csvEditor->Invalidate();
		}

		void RasterSymbolizerDialog::mnuEqualBreaks_Click(std::any sender, EventArgs *e)
		{
			std::wstring result;
			LogManager::DefaultLogManager::LogInputBox(this, L"How many color breaks do you want?", L"Enter a Value:", ValidationTypes::PositiveInteger, result);
			int count = Global::GetInteger(result);
			_rasterSymbolizer->CreateRandomBreaks(count);
			csvEditor->Invalidate();
			Focus();
		}

		void RasterSymbolizerDialog::mnuUniqueValues_Click(std::any sender, EventArgs *e)
		{
			if (_rasterSymbolizer->Raster == nullptr)
			{
				// log exception  
				LogManager::DefaultLogManager::LogMessageBox(ExceptionMessages::Raster_RasterUndefined, L"Invalid Opperation.");
				return;
			}
			int numRows = _rasterSymbolizer->Raster.NumRows;
			int numCols = _rasterSymbolizer->Raster.NumColumns;
			bool notified = false;

			// --------------------------- INTEGER -------------------------------------------
			if (_rasterSymbolizer->Raster->DataType == int::typeid)
			{
				std::vector<int> intList;


				IntRaster *intRaster = dynamic_cast<IntRaster*>(_rasterSymbolizer->Raster);
				if (intRaster == nullptr)
				{
					LogManager::DefaultLogManager::LogMessageBox(ExceptionMessages::Raster_RasterUndefined, L"Invalid Opperation.");
					return;
				}
				int intNoData = intRaster->IntNoDataValue;
				for (int row = 0; row < numRows; row++)
				{
					for (int col = 0; col < numCols; col++)
					{
						if (std::find(intList.begin(), intList.end(), intRaster->Data[row][col]) != intList.end() == false)
						{
							intList.push_back(intRaster->Data[row][col]);
							if (intList.size() > 100 && notified == false)
							{
								if (LogManager::DefaultLogManager::LogMessageBox(MessageStrings::MoreThan100UniqueValues, L"Slow Process Alert", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::No)
								{
									return;
								}
								notified = true;
							}
							if (intList.size() > 1000)
							{
								LogManager::DefaultLogManager::LogMessageBox(MessageStrings::TooManyUniqueValues, L"Too many values.", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
								return;
							}
						}
					}
				}
				_rasterSymbolizer->ColorBreaks->Clear();
				for (auto value : intList)
				{
					if (value != intNoData)
					{
						IColorCategory *cb = _rasterSymbolizer->AddColorBreak(value);
						Color *rand = Global::RandomTranslucent(_rasterSymbolizer->Opacity);
						cb->LowColor = rand;
						cb->HighColor = rand;
					}
				}
			}
			// --------------------------- Float -------------------------------------------

			if (_rasterSymbolizer->Raster->DataType == float::typeid)
			{
				std::vector<float> floatList;


				FloatRaster *floatRaster = dynamic_cast<FloatRaster*>(_rasterSymbolizer->Raster);
				if (floatRaster == nullptr)
				{
					LogManager::DefaultLogManager::LogMessageBox(ExceptionMessages::Raster_RasterUndefined, L"Invalid Opperation.");
					return;
				}
				float floatNoData = floatRaster->FloatNoDataValue;
				for (int row = 0; row < numRows; row++)
				{
					for (int col = 0; col < numCols; col++)
					{
						if (std::find(floatList.begin(), floatList.end(), floatRaster->Data[row][col]) != floatList.end() == false)
						{
							floatList.push_back(floatRaster->Data[row][col]);
							if (floatList.size() > 100)
							{
								if (LogManager::DefaultLogManager::LogMessageBox(MessageStrings::MoreThan100UniqueValues, L"Slow Process Alert", MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::No)
								{
									return;
								}
							}

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
