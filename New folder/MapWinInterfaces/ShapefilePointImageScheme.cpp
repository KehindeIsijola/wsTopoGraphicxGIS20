#include "ShapefilePointImageScheme.h"


namespace MapWindow
{
	namespace Interfaces
	{

		ShapefilePointImageScheme::ShapefilePointImageScheme(long long lyrHandle)
		{
			m_FieldIndex = -1;
			m_LastKnownLayerHandle = lyrHandle;
		}

		int ShapefilePointImageScheme::getNumberItems() const
		{
			return m_Items->Count;
		}

		Hashtable *ShapefilePointImageScheme::getItems() const
		{
			return m_Items;
		}

		Hashtable *ShapefilePointImageScheme::getItemVisibility() const
		{
			return m_ItemVisibility;
		}

		bool ShapefilePointImageScheme::GetVisible(const std::wstring &FieldValue)
		{
			if (!m_ItemVisibility->Contains(FieldValue))
			{
				return true;
			}
			return std::any_cast<bool>(m_ItemVisibility[FieldValue]);
		}

		void ShapefilePointImageScheme::SetVisible(const std::wstring &FieldValue, bool value)
		{
			if (m_ItemVisibility->Contains(FieldValue))
			{
				m_ItemVisibility[FieldValue] = value;
			}
			else
			{
				m_ItemVisibility->Add(FieldValue, value);
			}
		}

		int ShapefilePointImageScheme::GetImageIndex(const std::wstring &FieldValue)
		{
			if (!m_Items->Contains(FieldValue))
			{
				return -1;
			}
			else
			{
				return static_cast<int>(m_Items[FieldValue]);
			}
		}

		void ShapefilePointImageScheme::SetImageIndex(const std::wstring &FieldValue, int value)
		{
			if (m_Items->Contains(FieldValue))
			{
				m_Items[FieldValue] = value;
			}
			else
			{
				m_Items->Add(FieldValue, value);
			}
		}

		void ShapefilePointImageScheme::Clear()
		{
			m_Items->Clear();
			m_FieldIndex = -1;
		}

		long long ShapefilePointImageScheme::getFieldIndex() const
		{
			return m_FieldIndex;
		}

		void ShapefilePointImageScheme::setFieldIndex(long long value)
		{
			m_FieldIndex = value;
		}

		long long ShapefilePointImageScheme::getLastKnownLayerHandle() const
		{
			return m_LastKnownLayerHandle;
		}

		void ShapefilePointImageScheme::setLastKnownLayerHandle(long long value)
		{
			m_LastKnownLayerHandle = value;
		}
	}
}
