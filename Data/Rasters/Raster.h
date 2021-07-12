#pragma once

#include "IRaster.h"
#include "../Vectors/DataSet.h"
#include "RasterFileTypes.h"
#include "IValueGrid.h"
#include "IValueRow.h"
#include "IRasterBounds.h"
#include "RasterBounds.h"
#include "../IDataSet.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in January 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// Handles the native file functions for float grids, without relying on GDAL.
		/// </summary>
		template<>
		public ref class Raster<void> : DataSet, IRaster
		{
			#pragma region Events

			/// <summary>
			/// Occurs when attempting to copy or save to a filename that already exists.  A developer can tap into this event
			/// in order to display an appropriate message.  A cancel property allows the developer (and ultimately the user)
			/// decide if the specified event should ultimately be cancelled.
			/// </summary>
		public:
			virtual event EventHandler<MessageCancel^> ^FileExists;

			#pragma endregion

			#pragma region Private Variables

		private:
			IList<IRaster^> ^_bands;
			int _currentBand = 0; // This stores a counter for processes that need to modify progress messages to take into account multiple bands.
			String ^_customFileType;
			Type ^_dataType; // The data type like long, int, etc in a binary grid.
			int _endRow = 0;
			int _endColumn = 0;
			String ^_filename; // String filename
			RasterFileTypes _fileType = safe_cast<RasterFileTypes>(0); // The file format for the grid... this should only be Binary or ASCII
			bool _isInRam = false;
			double _mean = 0;
			double _minimum = 0;
			double _maximum = 0;
			double _noDataValue = 0; // A float for no-data values
			String ^_notes;
			int _numColumns = 0; // The count of the columns in the image
			int _numColumnsInFile = 0;
			int _numRows = 0; // The number of rows in an image
			int _numRowsInFile = 0;
			Int64 _numValueCells = 0;
			IValueGrid ^_values;
			IProgressHandler ^_progressHandler;
			List<IValueRow^> ^_rows;
			int _startRow = 0;
			int _startColumn = 0;
			double _stdDev = 0;
			Object ^_tag;
			IRasterBounds ^_bounds;
			int _pixelSpace = 0;
			int _lineSpace = 0;
			String ^_driverCode;
			array<String^> ^_options;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Set up the default values
			/// </summary>
		public:
			Raster()
			{
				_isInRam = true;
				_bands = gcnew List<IRaster^>();
			}


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a memberwise clone of this object.  Reference types will be copied, but
			/// they will still point to the same original object.  So a clone of this raster
			/// is pointing to the same underlying array of values etc.
			/// </summary>
			/// <returns>A Raster clone of this raster.</returns>
			virtual Object ^Clone() sealed
			{
				if (InternalDataSet != nullptr)
				{
					return InternalDataSet->Clone();
				}
				return MemberwiseClone();
			}

			/// <summary>
			/// Creates a new IRaster that has the identical characteristics and in-ram data to the original.
			/// </summary>
			/// <returns>A Copy of the original raster.</returns>
			virtual IRaster ^Copy()
			{
				if (InternalDataSet != nullptr)
				{
					return InternalDataSet->Copy();
				}
				throw gcnew NotImplementedException("Copy should be implemented in the internal, or sub classes.");
			}




			/// <summary>
			/// Creates a duplicate version of this file.  If copyValues is set to false, then a raster of NoData values is created
			/// that has the same georeferencing information as the source file of this Raster, even if this raster is just a window.
			/// </summary>
			/// <param name="filename">The string filename specifying where to create the new file.</param>
			/// <param name="copyValues">If this is false, the same size and georeferencing values are used, but they are all set to NoData.</param>
			virtual void Copy(String ^filename, bool copyValues)
			{
				if (InternalDataSet != nullptr)
				{
					InternalDataSet->Copy(filename, copyValues);
					return;
				}
				throw gcnew NotImplementedException("Copy should be implemented in the internal, or sub classes.");
			}






			/// <summary>
			/// This create new method implies that this provider has the priority for creating a new file.
			/// An instance of the dataset should be created and then returned.  By this time, the filename
			/// will already be checked to see if it exists, and deleted if the user wants to overwrite it.
			/// </summary>
			/// <param name="name">The string filename for the new instance</param>
			/// <param name="dataType">The data type to use for the raster</param>
			/// <param name="driverCode">The string short name of the driver for creating the raster</param>
			/// <param name="numBands">The number of bands to create in the raster</param>
			/// <param name="xSize">The number of columns in the raster</param>
			/// <param name="ySize">The number of rows in the raster</param>
			/// <param name="options">The options to be used.</param>
			void CreateNew(String ^name, String ^driverCode, int xSize, int ySize, int numBands, Type ^dataType, array<String^> ^options)
			{
				InternalDataSet = DataManager::DefaultDataManager::CreateRaster(name, driverCode, xSize, ySize, numBands, dataType, options);
			}





			/// <summary>
			/// Even if this is a window, this will cause this raster to show statistics calculated from the entire file.
			/// </summary>
			virtual void GetStatistics()
			{
				if (InternalDataSet != nullptr)
				{
					InternalDataSet->GetStatistics();
					return;
				}
				throw gcnew NotImplementedException(MessageStrings::NotImplemented);
			}






			/// <summary>
			/// Displays a dialog, allowing the users to open a raster.
			/// </summary>
			virtual void Open()
			{
				InternalDataSet = DataManager::DefaultDataManager::OpenRaster();
			}

			/// <summary>
			/// Opens the specified filename.  The DefaultDataManager will determine the best type of raster to handle the specified
			/// file based on the filename or characteristics of the file.
			/// </summary>
			/// <param name="filename">The string filename of the raster to open.</param>
			virtual void Open(String ^filename)
			{
				InternalDataSet = DataManager::DefaultDataManager::OpenRaster(filename, _isInRam, _progressHandler);
			}


			/// <summary>
			/// Saves the values to a the same file that was created or loaded.
			/// </summary>
			virtual void Save()
			{
				if (InternalDataSet != nullptr)
				{
					InternalDataSet->Save();
					return;
				}
				throw gcnew NotImplementedException(MessageStrings::NotImplemented);
			}

			/// <summary>
			/// Saves the curretn raster to the specified file.  The current driver code and options are used.
			/// </summary>
			/// <param name="filename">The string filename to save the raster to.</param>
			virtual void SaveAs(String ^filename)
			{
				SaveAs(filename, DriverCode, Options);
			}

			/// <summary>
			/// Saves the current raster to the specified file, using the specified driver, but with the 
			/// options currently specified in the Options property.
			/// </summary>
			/// <param name="filename">The string filename to save this raster as</param>
			/// <param name="driverCode">The string driver code.</param>
			virtual void SaveAs(String ^filename, String ^driverCode)
			{
				SaveAs(filename, driverCode, Options);
			}

			/// <summary>
			/// Saves the current raster to the specified file.
			/// </summary>
			/// <param name="driverCode">The driver code to use</param>
			/// <param name="options">the string array of options that depend on the format</param>
			/// <param name="filename">The string filename to save the current raster to.</param>
			virtual void SaveAs(String ^filename, String ^driverCode, array<String^> ^options)
			{
				// Create a new raster file
				IRaster ^newRaster = DataManager::DefaultDataManager::CreateRaster(filename, driverCode, NumColumns, NumRows, NumBands, DataType, options);

				// Copy the file based values
				// newRaster.Copy(Filename, true);

				// Copy the in memory values
				Raster<void> ^r = dynamic_cast<Raster^>(newRaster);
				if (r != nullptr)
				{
					r->SetData(this);
				}
				else
				{
					bool TO_DO_SAVE_AS_FOR_OTHER_IRASTER = true;
				}

				// Save the in-memory values.
				newRaster->Save();



				// If this had an internal raster before, it will replace it with the newly created one.
				// Since this object can't actually replace itself, it will start working with an internal
				// raster if it wasn't working with one already.
				InternalDataSet = newRaster;

			}



			/// <summary>
			/// This code is empty, but can be overridden in subtypes
			/// </summary>
			/// <param name="original"></param>
		protected:
			virtual void SetData(IRaster ^original)
			{

			}



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the size of each raster element in bytes.
			/// </summary>
		public:
			property int ByteSize
			{
				virtual int get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->ByteSize;
					}
					throw gcnew NotImplementedException("This should be implemented at a level where a type parameter can be parsed.");
				}
			}


			/// <summary>
			/// Gets or sets the RasterBounds class that contains georeference information.
			/// </summary>
			[Category("General"), TypeConverter(Forms::GeneralTypeConverter::typeid), Editor(Forms::PropertyGridEditor::typeid, System::Drawing::Design::UITypeEditor::typeid), Description("Gets or sets the RasterBounds class that contains detailed georeference information.")]
			property IRasterBounds ^Bounds
			{
				virtual IRasterBounds ^get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Bounds;
					}
					return _bounds;
				}
				virtual void set(IRasterBounds ^value)
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->Bounds = value;
						return;
					}
					_bounds = value;
				}
			}


			/// <summary>
			/// Gets or sets the list of bands, which are in turn rasters.  The rasters
			/// contain only one band each, instead of the list of all the bands like the
			/// parent raster.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IList<IRaster^> ^Bands
			{
				virtual IList<IRaster^> ^get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Bands;
					}
					return _bands;
				}
				virtual void set(IList<IRaster^> ^value)
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->Bands = value;
						return;
					}
					_bands = value;

				}
			}

			/// <summary>
			/// The geographic height of a cell the projected units.  Setting this will
			/// automatically adjust the affine coefficient to a negative value.
			/// </summary>
			[Category("General"), Description("The geographic height of a cell the projected units.  Setting this will automatically adjust the affine coefficient to a negative value.")]
			property double CellHeight
			{
				virtual double get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->CellHeight;
					}
					if (_bounds != nullptr)
					{
						return Math::Abs(_bounds->AffineCoefficients[5]);
					}
					return 0;
				}
				virtual void set(double value)
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->CellHeight = value;
						return;
					}
					// For backwards compatibility, people specifying CellHeight can be assumed
					// to want to preserve YllCenter, and not the Affine coefficient.
					_bounds->AffineCoefficients[3] = Bounds->BottomLeft().Y + value * NumRows;

					// This only allows you to change the magnitude of the cell height, not the direction.
					// For changing direction, control AffineCoefficients[5] directly.
					_bounds->AffineCoefficients[5] = Math::Sign(_bounds->AffineCoefficients[5]) * Math::Abs(value);
				}
			}


			/// <summary>
			/// The geographic width of a cell in the projected units
			/// </summary>
			[Category("General"), Description("The geographic width of a cell in the projected units.")]
			property double CellWidth
			{
				virtual double get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->CellWidth;
					}
					return Math::Abs(_bounds->AffineCoefficients[1]);
				}
				virtual void set(double value)
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->CellWidth = value;
						return;
					}
					_bounds->AffineCoefficients[1] = Math::Sign(_bounds->AffineCoefficients[1]) * Math::Abs(value);
				}
			}

			/// <summary>
			/// This provides a zero-based integer band index that specifies which of the internal bands
			/// is currently being used for requests for data.
			/// </summary>
			[Category("Data"), Description("This provides a zero-based integer band index that specifies which of the internal bands is currently being used for requests for data.")]
			property int CurrentBand
			{
				virtual int get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->CurrentBand;
					}
					return _currentBand;
				}
			protected:
				virtual void set(int value)
				{
					_currentBand = value;
				}
			}

			/// <summary>
			/// This does nothing unless the FileType property is set to custom.
			/// In such a case, this string allows new file types to be managed.
			/// </summary>
			[Category("Data"), Description("This does nothing unless the FileType property is set to custom.  In such a case, this string allows new file types to be managed.")]
			property String ^CustomFileType
			{
				virtual String ^get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->CustomFileType;
					}
					return _customFileType;
				}
			protected:
				virtual void set(String ^value)
				{
					_customFileType = value;
				}

			}

			/// <summary>
			/// This returns the RasterDataTypes enumeration clarifying the underlying data type for this raster.
			/// </summary>
			[Category("Data"), Description("This returns the RasterDataTypes enumeration clarifying the underlying data type for this raster.")]
			property Type ^DataType
			{
				virtual Type ^get() sealed
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->DataType;
					}
					return _dataType;
				}
				virtual void set(Type ^value) sealed
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->DataType = value;
						return;
					}
					_dataType = value;
				}
			}

			/// <summary>
			/// Gets or sets the driver code for this raster.
			/// </summary>
			property String ^DriverCode
			{
				virtual String ^get() sealed
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->DriverCode;
					}
					return _driverCode;
				}
				virtual void set(String ^value) sealed
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->DriverCode = value;
						return;
					}
					_driverCode = value;
				}
			}




			/// <summary>
			/// The integer column index for the right column of this raster.  Most of the time this will 
			/// be NumColumns - 1.  However, if this raster is a window taken from a larger raster, then
			/// it will be the index of the endColumn from the window.
			/// </summary>
			[Category("Window"), Description("The integer column index for the right column of this raster.  Most of the time this will be NumColumns - 1.  However, if this raster is a window taken from a larger raster, then it will be the index of the endColumn from the window.")]
			property int EndColumn
			{
				virtual int get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->EndColumn;
					}
					return _endColumn;

				}
			protected:
				virtual void set(int value)
				{
					_endColumn = value;
				}
			}

			/// <summary>
			/// The integer row index for the end row of this raster.  Most of the time this will 
			/// be numRows - 1.  However, if this raster is a window taken from a larger raster, then
			/// it will be the index of the endRow from the window.
			/// </summary>
			[Category("Window"), Description("The integer row index for the end row of this raster.  Most of the time this will  be numRows - 1.  However, if this raster is a window taken from a larger raster, then it will be the index of the endRow from the window.")]
			property int EndRow
			{
				virtual int get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->EndRow;
					}
					return _endRow;
				}
			protected:
				virtual void set(int value)
				{
					_endRow = value;
				}
			}

			/// <summary>
			/// Gets or Sets the complete path and filename of the current file
			/// </summary>
			[Category("Data"), Description("Gets or Sets the complete path and filename of the current file")]
			property String ^Filename
			{
				virtual String ^get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Filename;
					}
					return _filename;
				}
				virtual void set(String ^value)
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->Filename = value;
						return;
					}
					_filename = value;
				}
			}

			/// <summary>
			/// Returns the grid file type.  Only Binary or ASCII are supported natively, without GDAL.
			/// </summary>
			[Category("Data"), Description("Returns the grid file type.  Only Binary or ASCII are supported natively, without GDAL.")]
			property RasterFileTypes FileType
			{
				virtual RasterFileTypes get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->FileType;
					}
					return _fileType;
				}
				virtual void set(RasterFileTypes value)
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->FileType = value;
						return;
					}
					_fileType = value;
				}
			}





			/// <summary>
			/// Gets or sets a boolean that is true if the data for this raster is in memory.
			/// </summary>
			[Category("Data"), Description("Gets or sets a boolean that is true if the data for this raster is in memory.")]
			property bool IsInRam
			{
				virtual bool get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->IsInRam;
					}
					return _isInRam;
				}
			protected:
				virtual void set(bool value)
				{
					_isInRam = value;
				}
			}

			/// <summary>
			/// A parameter for accessing some GDAL data.  This fequently does nothing and is usually 0.
			/// </summary>
			property int LineSpace
			{
				int get()
				{
					return _lineSpace;
				}
				void set(int value)
				{
					_lineSpace = value;
				}
			}

			/// <summary>
			/// Gets the maximum data value, not counting no-data values in the grid.
			/// </summary>
			[Category("Statistics"), Description("Gets the maximum data value, not counting no-data values in the grid.")]
			property double Maximum
			{
				virtual double get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Maximum;
					}
					if (Value->Updated)
					{
						GetStatistics();
					}
					return _maximum;
				}
			protected:
				virtual void set(double value)
				{
					_maximum = value;
				}
			}

			/// <summary>
			/// Gets the mean of the non-NoData values in this grid.  If the data is not InRam, then
			/// the GetStatistics method must be called before these values will be correct.
			/// </summary>
			[Category("Statistics"), Description("Gets the mean of the non-NoData values in this grid.  If the data is not InRam, then the GetStatistics method must be called before these values will be correct.")]
			property double Mean
			{
				virtual double get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Mean;
					}
					if (Value->Updated)
					{
						GetStatistics();
					}
					return _mean;
				}
			protected:
				virtual void set(double value)
				{
					_mean = value;
				}
			}


			/// <summary>
			/// Gets the minimum data value that is not classified as a no data value in this raster.
			/// </summary>
			[Category("Statistics"), Description("Gets the minimum data value that is not classified as a no data value in this raster.")]
			property double Minimum
			{
				virtual double get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Minimum;
					}
					if (Value->Updated)
					{
						GetStatistics();
					}
					return _minimum;
				}
			protected:
				virtual void set(double value)
				{
					System::Diagnostics::Debug::Assert(value > -100000);
					_minimum = value;
				}
			}





			/// <summary>
			/// A double showing the no-data value for this raster.
			/// </summary>
			[Category("Data"), Description("A double showing the no-data value for this raster.")]
			property double NoDataValue
			{
				virtual double get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->NoDataValue;
					}
					return _noDataValue;
				}
				virtual void set(double value)
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->NoDataValue = value;
						return;
					}
					_noDataValue = value;
				}
			}

			/// <summary>
			/// For binary rasters this will get cut to only 256 characters.
			/// </summary>
			[Category("General"), Description("For binary rasters this will get cut to only 256 characters.")]
			property String ^Notes
			{
				virtual String ^get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Notes;
					}
					return _notes;
				}
				virtual void set(String ^value)
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->Notes = value;
						return;
					}
					_notes = value;
				}
			}





			/// <summary>
			/// Gets the number of bands.  In most traditional grid formats, this is 1.  For RGB images,
			/// this would be 3.  Some formats may have many bands.
			/// </summary>
			[Category("General"), Description("Gets the number of bands.  In most traditional grid formats, this is 1.  For RGB images, this would be 3.  Some formats may have many bands.")]
			property int NumBands
			{
				virtual int get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->NumBands;
					}
					return _bands->Count;
				}
			}

			/// <summary>
			/// Gets the horizontal count of the cells in the raster.
			/// </summary>
			[Category("General"), Description("Gets the horizontal count of the cells in the raster.")]
			property int NumColumns
			{
				virtual int get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->NumColumns;
					}
					return _numColumns;
				}
				virtual void set(int value)
				{
					_numColumns = value;
					if (_numColumns > 0 && _numRows > 0 && _bounds != nullptr)
					{
						_bounds = gcnew RasterBounds(NumRows, NumColumns, _bounds->AffineCoefficients);
					}
				}
			}

			/// <summary>
			/// Gets the integer count of the number of columns in the source or file that this
			/// raster is a window from.  (Usually this will be the same as NumColumns)
			/// </summary>
			[Category("Window"), Description("Gets the integer count of the number of columns in the source or file that this raster is a window from.  (Usually this will be the same as NumColumns)")]
			property int NumColumnsInFile
			{
				virtual int get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->NumColumnsInFile;
					}
					return _numColumnsInFile;
				}
			protected:
				virtual void set(int value)
				{
					_numColumnsInFile = value;
				}
			}



			/// <summary>
			/// Gets the vertical count of the cells in the raster.
			/// </summary>
			[Category("General"), Description("Gets the vertical count of the cells in the raster.")]
			property int NumRows
			{
				virtual int get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->NumRows;
					}
					return _numRows;
				}
				virtual void set(int value)
				{
					_numRows = value;
					if (_numColumns > 0 && _numRows > 0 && _bounds != nullptr)
					{
						_bounds = gcnew RasterBounds(value, NumColumns, _bounds->AffineCoefficients);
					}
				}
			}

			/// <summary>
			/// Gets the integer count of the number of rows in the source or file that this
			/// raster is a window from.  (Usually this will be the same as NumColumns.)
			/// </summary>
			[Category("Window"), Description("Gets the integer count of the number of rows in the source or file that this raster is a window from.  (Usually this will be the same as NumColumns.)")]
			property int NumRowsInFile
			{
				virtual int get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->NumRowsInFile;
					}
					return _numRowsInFile;
				}
			protected:
				virtual void set(int value)
				{
					_numRowsInFile = value;
				}
			}

			/// <summary>
			/// Gets the count of the cells that are not no-data.  If the data is not InRam, then
			/// you will have to first call the GetStatistics() method to gain meaningul values.
			/// </summary>
			[Category("Statistics"), Description("Gets the count of the cells that are not no-data.  If the data is not InRam, then you will have to first call the GetStatistics() method to gain meaningul values.")]
			property Int64 NumValueCells
			{
				virtual Int64 get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->NumValueCells;
					}
					return _numValueCells;
				}
			protected:
				virtual void set(Int64 value)
				{
					_numValueCells = value;
				}
			}

			/// <summary>
			/// An extra string array of options that exist for support of some types of GDAL supported raster drivers
			/// </summary>
			property array<String^> ^Options
			{
				virtual array<String^> ^get() sealed
				{
					return _options;
				}
				virtual void set(array<String^> ^value) sealed
				{
					_options = value;
				}
			}


			/// <summary>
			/// A parameter for accessing GDAL.  This frequently does nothing and is usually 0.
			/// </summary>
			property int PixelSpace
			{
				int get()
				{
					return _pixelSpace;
				}
				void set(int value)
				{
					_pixelSpace = value;
				}
			}



			/// <summary>
			/// Gets the last progress handler that was set for this raster.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IProgressHandler ^ProgressHandler
			{
				virtual IProgressHandler ^get() sealed
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->ProgressHandler;
					}
					return _progressHandler;
				}
				virtual void set(IProgressHandler ^value) sealed
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->ProgressHandler = value;
						return;
					}
					_progressHandler = value;
				}
			}


			/// <summary>
			/// Gets a list of the rows in this raster that can be accessed independantly.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property List<IValueRow^> ^Rows
			{
				virtual List<IValueRow^> ^get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Rows;
					}
					return _rows;
				}
			protected:
				virtual void set(List<IValueRow^> ^value)
				{
					_rows = value;
				}
			}

			/// <summary>
			/// The integer column index for the left column of this raster.  Most of the time this will 
			/// be 0.  However, if this raster is a window taken from a file, then
			/// it will be the row index in the file for the top row of this raster.
			/// </summary>
			[Category("Window"), Description("The integer column index for the left column of this raster.  Most of the time this will be 0.  However, if this raster is a window taken from a larger raster, then it will be the index of the startRow from the window.")]
			property int StartColumn
			{
				virtual int get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->StartColumn;
					}
					return _startColumn;
				}
			protected:
				virtual void set(int value)
				{
					_startColumn = value;
				}
			}

			/// <summary>
			/// The integer row index for the top row of this raster.  Most of the time this will 
			/// be 0.  However, if this raster is a window taken from a file, then
			/// it will be the row index in the file for the left row of this raster.
			/// </summary>
			[Category("Window"), Description("The integer row index for the top row of this raster.  Most of the time this will be 0.  However, if this raster is a window taken from a larger raster, then it will be the index of the startRow from the window.")]
			property int StartRow
			{
				virtual int get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->StartRow;
					}
					return _startRow;
				}
			protected:
				virtual void set(int value)
				{
					_startRow = value;
				}
			}


			/// <summary>
			/// Gets the standard deviation of all the Non-nodata cells.  If the data is not InRam,
			/// then you will have to first call the GetStatistics() method to get meaningful values.
			/// </summary>
			[Category("Statistics"), Description("Gets the standard deviation of all the Non-nodata cells.  If the data is not InRam,then you will have to first call the GetStatistics() method to get meaningful values.")]
			property double StdDeviation
			{
				virtual double get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->StdDeviation;
					}
					if (Value->Updated)
					{
						GetStatistics();
					}
					return _stdDev;
				}
			protected:
				virtual void set(double value)
				{
					_stdDev = value;
				}
			}



			 /// <summary>
			/// This is provided for future developers to link this raster to other entities.
			/// It has no function internally, so it can be manipulated safely.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Object ^Tag
			{
				virtual Object ^get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Tag;
					}
					return _tag;
				}
				virtual void set(Object ^value)
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->Tag = value;
						return;
					}
					_tag = value;
				}
			}



			/// <summary>
			/// Gets or sets the value on the CurrentBand given a row and column undex
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IValueGrid ^Value
			{
				virtual IValueGrid ^get()
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Value;
					}
					return _values;
				}
				virtual void set(IValueGrid ^value)
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->Value = value;
						return;
					}
					_values = value;
				}
			}

			 /// <summary>
			/// Gets or sets the X position of the lower left data cell.
			/// Setting this will adjust only the _affine[0] coefficient to ensure that the
			/// lower left corner ends up in the specified location, while keeping all the
			/// other affine coefficients the same.  This is like a horizontal Translate
			/// that locks into place the center of the lower left corner of the image.
			/// </summary>
			[Category("General"), Description("Gets or sets the X position of the lower left data cell.  " + "Setting this will adjust only the _affine[0] coefficient to ensure that the " + "lower left corner ends up in the specified location, while keeping all the " + "other affine coefficients the same.  This is like a horizontal Translate " + "that locks into place the center of the lower left corner of the image.")]
			property double Xllcenter
			{
				virtual double get() sealed
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Xllcenter;
					}
					array<double> ^affine = _bounds->AffineCoefficients;
					return affine[0] + affine[1] * .5 + affine[2] * (_numColumns - .5);
				}
				virtual void set(double value) sealed
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->Xllcenter = value;
						return;
					}
					array<double> ^affine = _bounds->AffineCoefficients;
					if (affine == nullptr)
					{
						affine = gcnew array<double>(6);
						affine[1] = 1;
						affine[3] = _numRows;
						affine[5] = -1;
					}
					if (affine[1] == 0)
					{
						affine[1] = 1;
					}
					affine[0] = value - affine[1] * .5 - affine[2] * (_numColumns - .5);

				}
			}

			/// <summary>
			/// Gets or sets the Y position of the lower left data cell. 
			/// Setting this will adjust only the _affine[0] coefficient to ensure that the
			/// lower left corner ends up in the specified location, while keeping all the
			/// other affine coefficients the same.  This is like a horizontal Translate
			/// that locks into place the center of the lower left corner of the image.
			/// </summary>
			[Category("General"), Description("Gets or sets the Y position of the lower left data cell.  " + "Setting this will adjust only the _affine[0] coefficient to ensure that the " + "lower left corner ends up in the specified location, while keeping all the " + "other affine coefficients the same.  This is like a horizontal Translate " + "that locks into place the center of the lower left corner of the image.")]
			property double Yllcenter
			{
				virtual double get() sealed
				{
					if (InternalDataSet != nullptr)
					{
						return InternalDataSet->Yllcenter;
					}
					array<double> ^affine = _bounds->AffineCoefficients;
					return affine[3] + affine[4] * .5 + affine[5] * (_numRows - .5);
				}
				virtual void set(double value) sealed
				{
					if (InternalDataSet != nullptr)
					{
						InternalDataSet->Yllcenter = value;
						return;
					}
					array<double> ^affine = _bounds->AffineCoefficients;
					if (affine == nullptr)
					{
						affine = gcnew array<double>(6);
						affine[1] = 1;
						affine[3] = _numRows;
					}
					if (affine[5] == 0)
					{
					   // Cell Height can't be 0
					  affine[5] = -1;
					}
					affine[3] = value - affine[4] * .5 - affine[5] * (_numRows - .5);
				}
			}


			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Fires the FileExists method.  If this returns true, then the action should be cancelled.
			/// </summary>
			/// <param name="filename">The filename to write to</param>
			/// <returns>Boolean, true if the user doesn't want to overwrite</returns>
		protected:
			bool OnFileExists(String ^filename)
			{
				if (FileExists != nullptr)
				{
					MessageCancel ^mc = gcnew MessageCancel(MessageStrings::FileExists_S->Replace("%S", filename));
					FileExists(this, mc);
					return mc->Cancel;
				}
				return false;
			}

			/// <summary>
			/// Gets the internal dataset as an IRaster
			/// </summary>
			property IRaster ^InternalDataSet
			{
				IRaster ^get() new
				{
					return dynamic_cast<IRaster^>(DataSet::InternalDataSet);
				}
				void set(IRaster ^value) new
				{
					DataSet::InternalDataSet = value;
				}
			}

			#pragma endregion


			#pragma region Static Methods

			/// <summary>
			/// This create new method implies that this provider has the priority for creating a new file.
			/// An instance of the dataset should be created and then returned.  By this time, the filename
			/// will already be checked to see if it exists, and deleted if the user wants to overwrite it.
			/// </summary>
			/// <param name="name">The string filename for the new instance</param>
			/// <param name="dataType">The data type to use for the raster</param>
			/// <param name="driverCode">The string short name of the driver for creating the raster</param>
			/// <param name="numBands">The number of bands to create in the raster</param>
			/// <param name="xSize">The number of columns in the raster</param>
			/// <param name="ySize">The number of rows in the raster</param>
			/// <param name="options">The options to be used.</param>
			/// <returns>An IRaster</returns>
		public:
			static IRaster ^Create(String ^name, String ^driverCode, int xSize, int ySize, int numBands, Type ^dataType, array<String^> ^options)
			{
				return DataManager::DefaultDataManager::CreateRaster(name, driverCode, xSize, ySize, numBands, dataType, options);
			}





			/// <summary>
			/// For TopoGraphicxGIS style binary grids, this returns the filetype
			/// </summary>
			/// <param name="Filename">The filename with extension to test</param>
			/// <returns>A GridFileTypes enumeration listing which file type this is</returns>
			static RasterFileTypes GetGridFileType(String ^Filename)
			{
				// Get the extension with period from the filename
				String ^Extension = System::IO::Path::GetExtension(Filename);

				// Compare the strings, ignoring case
				if (String::Compare(Extension, ".ASC", true) == 0)
				{
					return RasterFileTypes::ASCII;
				}
				if (String::Compare(Extension, ".ARC", true) == 0)
				{
					return RasterFileTypes::ASCII;
				}
				if (String::Compare(Extension, ".BGD", true) == 0)
				{
					return RasterFileTypes::BINARY;
				}
				if (String::Compare(Extension, ".FLT", true) == 0)
				{
					return RasterFileTypes::FLT;
				}
				if (String::Compare(Extension, ".ADF", true) == 0)
				{
					return RasterFileTypes::ESRI;
				}
				if (String::Compare(Extension, ".ECW", true) == 0)
				{
					return RasterFileTypes::ECW;
				}
				if (String::Compare(Extension, ".BIL", true) == 0)
				{
					return RasterFileTypes::BIL;
				}
				if (String::Compare(Extension, ".SID", true) == 0)
				{
					return RasterFileTypes::MrSID;
				}
				if (String::Compare(Extension, ".AUX", true) == 0)
				{
					return RasterFileTypes::PAUX;
				}
				if (String::Compare(Extension, ".PIX", true) == 0)
				{
					return RasterFileTypes::PCIDsk;
				}
				if (String::Compare(Extension, ".DHM", true) == 0)
				{
					return RasterFileTypes::DTED;
				}
				if (String::Compare(Extension, ".DT0", true) == 0)
				{
					return RasterFileTypes::DTED;
				}
				if (String::Compare(Extension, ".DT1", true) == 0)
				{
					return RasterFileTypes::DTED;
				}
				if (String::Compare(Extension, ".TIF", true) == 0)
				{
					return RasterFileTypes::GeoTiff;
				}
				if (String::Compare(Extension, ".IMG", true) == 0)
				{
					return RasterFileTypes::BIL;
				}
				if (String::Compare(Extension, ".DDF", true) == 0)
				{
					return RasterFileTypes::SDTS;
				}
				return RasterFileTypes::CUSTOM;
			}


			/// <summary>
			/// This instructs the default data manager to open an open file dialog with the dialog filter set to the RasterReadFilter.
			/// </summary>
			/// <returns></returns>
			static IRaster ^OpenFile()
			{
				return DataManager::DefaultDataManager::OpenRaster();
			}

			/// <summary>
			/// This is significantly m
			/// </summary>
			/// <param name="filename">The string full path for the filename to open</param>
			/// <returns>A Raster object which is actually one of the type specific rasters, like FloatRaster.</returns>
			static IRaster ^OpenFile(String ^filename)
			{

				// Ensure that the filename is valid
				if (filename == nullptr)
				{
					throw gcnew NullLogException("filename");
				}
				if (System::IO::File::Exists(filename) == false)
				{
					throw gcnew FileNotFoundLogException("filename");
				}

				// default to opening values into ram
				IDataSet ^dataset = DataManager::DefaultDataManager::OpenFile(filename);
				return dynamic_cast<Raster^>(dataset);




			}

			/// <summary>
			/// Returns a native raster of the appropriate file type and data type by parsing the filename.
			/// </summary>
			/// <param name="filename">The string filename to attempt to open with a native format</param>
			/// <param name="inRam">The boolean value.</param>
			/// <returns>An IRaster which has been opened to the specified file.</returns>
			static IRaster ^OpenFile(String ^filename, bool inRam)
			{
				// Ensure that the filename is valid
				if (filename == nullptr)
				{
					throw gcnew NullLogException("filename");
				}
				if (System::IO::File::Exists(filename) == false)
				{
					throw gcnew FileNotFoundLogException("filename");
				}

				// default to opening values into ram
				IDataSet ^dataset = DataManager::DefaultDataManager::OpenFile(filename, inRam);
				return dynamic_cast<Raster^>(dataset);
			}

			/// <summary>
			/// Returns a native raster of the appropriate file type and data type by parsing the filename.
			/// </summary>
			/// <param name="filename">The string filename to attempt to open with a native format</param>
			/// <param name="inRam">The boolean value.</param>
			/// <param name="progressHandler">An overriding progress manager for this process</param>
			/// <returns>An IRaster which has been opened to the specified file.</returns>
			static IRaster ^OpenFile(String ^filename, bool inRam, IProgressHandler ^progressHandler)
			{
				if (filename == nullptr)
				{
					throw gcnew NullLogException("filename");
				}
				if (System::IO::File::Exists(filename) == false)
				{
					throw gcnew FileNotFoundLogException("filename");
				}

				// default to opening values into ram
				IDataSet ^dataset = DataManager::DefaultDataManager::OpenFile(filename, inRam, progressHandler);
				return dynamic_cast<Raster^>(dataset);
			}





			#pragma endregion






		};
	}
}
