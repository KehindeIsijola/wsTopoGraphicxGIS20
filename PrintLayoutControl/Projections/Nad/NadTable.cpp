#include "NadTable.h"
#include "../ProjectionException.h"
#include "../ProjectionMessages.Designer.h"

using namespace System;
using namespace System::IO;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		NadTable::NadTable()
		{

		}

		NadTable::NadTable(Stream ^llaFileStream)
		{
			ReadStream(llaFileStream);
		}

		void NadTable::ReadLlaFile(String ^filename)
		{
			Stream ^str = gcnew FileStream(filename, FileMode::Open, FileAccess::Read);
			ReadStream(str);
		}

		void NadTable::ReadStream(Stream ^str)
		{
			StreamReader ^sr = gcnew StreamReader(str);
			_name = sr->ReadLine();
			String ^numText = sr->ReadToEnd();
			array<Char> ^separators = gcnew array<Char> {' ', ',', ':', safe_cast<Char>(10)};
			array<String^> ^values = numText->Split(separators, StringSplitOptions::RemoveEmptyEntries);
			_numLambdas = int::Parse(values[0]);
			_numPhis = int::Parse(values[1]);
			_lowerLeft.Lambda = double::Parse(values[3]) * DegToRad;
			_lowerLeft.Phi = double::Parse(values[4]) * DegToRad;
			_cellSize.Lambda = double::Parse(values[5]) * DegToRad;
			_cellSize.Phi = double::Parse(values[6]) * DegToRad;
			int p = 7;
			_cvs = gcnew array<array<PhiLam>^>(_numPhis);
			for (int i = 0; i < _numPhis; i++)
			{
				_cvs[i] = gcnew array<PhiLam>(_numLambdas);
				int iCheck = int::Parse(values[p]);
				if (iCheck != i)
				{
					throw gcnew ProjectionException(ProjectionMessages::IndexMismatch);
				}
				p++;
				double lam = Int64::Parse(values[p]) * USecToRad;
				_cvs[i][0].Lambda = lam;
				p++;
				double phi = Int64::Parse(values[p]) * USecToRad;
				_cvs[i][0].Phi = phi;
				p++;
				for (int j = 1; j < _numLambdas; j++)
				{
					lam += Int64::Parse(values[p]) * USecToRad;
					_cvs[i][j].Lambda = lam;
					p++;
					phi += Int64::Parse(values[p]) * USecToRad;
					_cvs[i][j].Phi = phi;
					p++;
				}
			}

		}

		String ^NadTable::Name::get()
		{
			return _name;
		}

		void NadTable::Name::set(String ^value)
		{
			_name = value;
		}

		PhiLam NadTable::LowerLeft::get()
		{
			return _lowerLeft;
		}

		void NadTable::LowerLeft::set(PhiLam value)
		{
			_lowerLeft = value;
		}

		PhiLam NadTable::CellSize::get()
		{
			return _cellSize;
		}

		void NadTable::CellSize::set(PhiLam value)
		{
			_cellSize = value;
		}

		int NadTable::NumPhis::get()
		{
			return _numPhis;
		}

		void NadTable::NumPhis::set(int value)
		{
			_numPhis = value;
		}

		int NadTable::NumLambdas::get()
		{
			return _numLambdas;
		}

		void NadTable::NumLambdas::set(int value)
		{
			_numLambdas = value;
		}

		array<array<PhiLam>^> ^NadTable::CVS::get()
		{
			return _cvs;
		}

		void NadTable::CVS::set(array<array<PhiLam>^> ^value)
		{
			_cvs = value;
		}
	}
}
