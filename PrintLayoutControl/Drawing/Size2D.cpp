#include "Size2D.h"

using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Size2D::Size2D()
		{

		}

		Size2D::Size2D(double width, double height)
		{
			Width = width;
			Height = height;
		}

		bool Size2D::Equals(Object ^obj)
		{
			if (obj == nullptr)
			{
				return false;
			}
			Size2D ^other = dynamic_cast<Size2D^>(obj);
			if ((safe_cast<Object^>(other)) == nullptr)
			{
				return false;
			}
			return Equals(other);
		}

		bool Size2D::Equals(Size2D ^size)
		{
			if ((safe_cast<Object^>(size)) == nullptr)
			{
				return false;
			}
			return (size->Width == Width && size->Height == Height);
		}

		String ^Size2D::ToString()
		{
			return Width + ", " + Height;
		}

		bool Size2D::operator == (Size2D ^a, Size2D ^b)
		{
			if ((safe_cast<Object^>(a)) == nullptr && (safe_cast<Object^>(b)) == nullptr)
			{
				return true;
			}
			if (safe_cast<Object^>(a) == nullptr)
			{
				return false;
			}
			if (safe_cast<Object^>(b) == nullptr)
			{
				return false;
			}
			return (a->Width == b->Width && a->Height == b->Height);
		}

		bool Size2D::operator != (Size2D ^a, Size2D ^b)
		{
			if ((safe_cast<Object^>(a)) == nullptr && (safe_cast<Object^>(b)) == nullptr)
			{
				return false;
			}
			if ((safe_cast<Object^>(a)) == nullptr)
			{
				return true;
			}
			if ((safe_cast<Object^>(b)) == nullptr)
			{
				return true;
			}
			return !(a->Width == b->Width && a->Height == b->Height);
		}

		int Size2D::GetHashCode()
		{
			return Descriptor::GetHashCode();
		}

		void Size2D::OnRandomize(Random ^generator)
		{
			Width = generator->NextDouble() * 100;
			Height = generator->NextDouble() * 100;
		}
	}
}
