#pragma once

class CMyMFCRibbonButton : public CMFCRibbonButton{
public:
  using CMFCRibbonButton::CMFCRibbonButton;

  virtual void OnShowPopupMenu() override {
    CMFCRibbonButton::OnShowPopupMenu();
  }
};