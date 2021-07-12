#pragma once

#include <string>
#include <any>



namespace MapWindow
{
	namespace Interfaces
	{
		class ShapefilePointImageScheme
		{
		public:
			Hashtable *m_Items = new Hashtable();
			Hashtable *m_ItemVisibility = new Hashtable();
		private:
			long long m_FieldIndex = 0;
			long long m_LastKnownLayerHandle = 0;

		public:
			virtual ~ShapefilePointImageScheme()
			{
				delete m_Items;
				delete m_ItemVisibility;
			}

			ShapefilePointImageScheme(long long lyrHandle);

			int getNumberItems() const;


			Hashtable *getItems() const;

			Hashtable *getItemVisibility() const;

			bool GetVisible(const std::wstring &FieldValue);

			void SetVisible(const std::wstring &FieldValue, bool value);

			int GetImageIndex(const std::wstring &FieldValue);

			void SetImageIndex(const std::wstring &FieldValue, int value);

			void Clear();

			long long getFieldIndex() const;
			void setFieldIndex(long long value);

			long long getLastKnownLayerHandle() const;
			void setLastKnownLayerHandle(long long value);

		};
	}
}
