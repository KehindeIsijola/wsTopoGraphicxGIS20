#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class Field; } }

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Diagnostics;
using namespace System::IO;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// A class for controling the attribute table related information for a shapefile.
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid), CLSCompliant(true)]
		public ref class AttributeTable
		{
			/// <summary>
			/// Occurs after content has been loaded into the attribute data.
			/// </summary>
		public:
			event EventHandler ^AttributesFilled;

			#pragma region Variables

		private:
			int _numRecords = 0;
			DateTime _updateDate;
			int _headerLength = 0;
			int _recordLength = 0;
			int _numFields = 0;
			List<Field^> ^_columns;
			Byte _fileType = 0;
			BinaryWriter ^_writer;
			String ^_filename;
			DataTable ^_dataTable;
			IProgressHandler ^_progressHandler;
			ProgressMeter ^_progressMeter;

			// Constant for the size of a record
			static constexpr int FileDescriptorSize = 32;
			bool _attributesPopulated = false;
			array<Char> ^_characterContent;
			array<Int64> ^_offsets;
			bool _hasDeletedRecords = false;
			Stopwatch ^_dataRowWatch;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of an attribute table with no file reference
			/// </summary>
		public:
			AttributeTable();

			/// <summary>
			/// Creates a new AttributeTable with the specified filename, or opens
			/// an existing file with that name.
			/// </summary>
			/// <param name="filename"></param>
			AttributeTable(String ^filename);

		private:
			void Configure();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Reads all the information from the file, including the vector shapes and the database component.
			/// </summary>
		public:
			void Open(String ^filename);


			/// <summary>
			/// This populates the table with data from the file.
			/// </summary>
			/// <param name="numRows">In the event that the dbf file is not found, this indicates how many blank rows should exist in the attribute table.</param>
			void Fill(int numRows);


			/// <summary>
			/// Attempts to save the file to the path specified by the Filename property.
			/// This should be the .shp extension.
			/// </summary>
			void Save();

			/// <summary>
			/// Saves this table to the specified filename
			/// </summary>
			/// <param name="filename">The string filename to save to</param>
			/// <param name="overwrite">A boolean indicating whether or not to write over the file if it exists.</param>
			void SaveAs(String ^filename, bool overwrite);


		private:
			void UpdateSchema();

			// Tests to see if the list of columns contains the specified name or not.
			bool ColumnNameExists(String ^name);


			/// <summary>
			/// This appends the content of one datarow to a dBase file.
			/// </summary>
			/// <exception cref="ArgumentNullException">The columnValues parameter was null</exception>
			/// <exception cref="InvalidOperationException">Header records need to be written first.</exception>
			/// <exception cref="InvalidDataException">Table property of columnValues parameter cannot be null.</exception>
		public:
			void WriteTable();

			/// <summary>
			/// Writes a number of spaces equal to numspaces
			/// </summary>
			/// <param name="numspaces">The integer number of spaces to write</param>
			void WriteSpaces(int numspaces);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="number"></param>
			/// <param name="length"></param>
			/// <param name="decimalCount"></param>
			void Write(double number, int length, int decimalCount);

			/// <summary>
			/// Writes an integer so that it is formatted for dbf.  This is still buggy since it is possible to lose info here.
			/// </summary>
			/// <param name="number">The long value</param>
			/// <param name="length">The length of the field.</param>
			/// <param name="decimalCount">The number of digits after the decimal</param>
			void Write(Int64 number, int length, int decimalCount);


			/// <summary>
			/// 
			/// </summary>
			/// <param name="number"></param>
			/// <param name="length"></param>
			/// <param name="decimalCount"></param>
			void Write(float number, int length, int decimalCount);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="text"></param>
			/// <param name="length"></param>
			void Write(String ^text, int length);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="date"></param>
			void WriteDate(DateTime date);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="flag"></param>
			void Write(bool flag);


			/// <summary>
			/// Write the header data to the DBF file.
			/// </summary>
			/// <param name="writer"></param>
			void WriteHeader(BinaryWriter ^writer);

		private:
			static bool IsNull(array<Char> ^CharArray);

			/// <summary>
			/// Read a single dbase record
			/// </summary>
			/// <returns>Returns an IFeature with information appropriate for the current row in the table</returns>
			DataRow ^ReadTableRowFromChars(int currentRow);


			/// <summary>
			/// Read the header data from the DBF file.
			/// </summary>
			/// <param name="reader">BinaryReader containing the header.</param>
			void ReadTableHeader(BinaryReader ^reader);



			/// <summary>
			/// This systematically copies all the existing values to a new data column with the same properties,
			/// but with a new data type.  Values that cannot convert will be set to null.
			/// </summary>
			/// <param name="oldDataColumn">The old data column to update</param>
			/// <param name="newDataType">The new data type that the column should become</param>
			/// <param name="currentRow">The row up to which values should be changed for</param>
			/// <param name="columnIndex">The column index of the field being changed</param>
			/// <returns>An integer list showing the index values of the rows where the conversion failed.</returns>
		public:
			List<int> ^UpgradeColumn(Field ^oldDataColumn, Type ^newDataType, int currentRow, int columnIndex);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// gets or sets whether the Attributes have been populated.  If data was "opened" from a file,
			/// and a query is made to the DataTable while _attributesPopulated is false, then
			/// a Fill method will be called automatically
			/// </summary>
			property bool AttributesPopulated
			{
				bool get();
				void set(bool value);
			}


			/// <summary>
			/// The byte length of the header
			/// </summary>
			property int HeaderLength
			{
				int get();
			}


			/// <summary>
			/// The columns
			/// </summary>
			property List<Field^> ^Columns
			{
				List<Field^> ^get();
				void set(List<Field^> ^value);
			}

			/// <summary>
			/// The file type
			/// </summary>
			property Byte FileType
			{
				Byte get();
			}

			/// <summary>
			/// The filename of the dbf file
			/// </summary>
			property String ^Filename
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Number of records
			/// </summary>
			property int NumRecords
			{
				int get();
			}

			/// <summary>
			/// Gets or sets the progress handler for this Attribute table.
			/// </summary>
			property IProgressHandler ^ProgressHandler
			{
				IProgressHandler ^get();
				void set(IProgressHandler ^value);
			}

			/// <summary>
			/// Gets or sets the progress meter that is directly tied to the progress handler
			/// </summary>
		protected:
			property ProgressMeter ^ProgressMeter
			{
				ProgressMeter ^get();
				void set(ProgressMeter ^value);
			}

			/// <summary>
			/// The byte length of each record
			/// </summary>
		public:
			property int RecordLength
			{
				int get();
			}

			/// <summary>
			/// DataSet
			/// </summary>
			property DataTable ^Table
			{
				DataTable ^get();
				void set(DataTable ^value);
			}


			/// <summary>
			/// Last date written to 
			/// </summary>
			property DateTime UpdateDate
			{
				DateTime get();
			}

			/// <summary>
			/// Fires the AttributesFilled event
			/// </summary>
		protected:
			virtual void OnAttributesFilled();

			#pragma endregion
		};
	}
}
