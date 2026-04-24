#pragma once
#include <QObject>

class RibbonBar;
class RibbonManager;
class RibbonPage;

class AppController : public QObject {
    Q_OBJECT

public:
    explicit AppController(RibbonManager *Manager, QObject *parent = nullptr);

private slots:
    // 文件
    void onNewFile();
    void onOpenFile();
    void onSaveFile();

    // 编辑
    void onUndo();
    void onRedo();
    void onCopy();
    void onPaste();
    void onCut();

    // 视图
    void onFitAll();
    void onFrontView();
    void onTopView();
    void onIsometricView();

    // 几何
    void onCreateBox();
    void onCreateCylinder();
    void onCreateSphere();
    void onBooleanUnion();
    void onBooleanCut();
    void onBooleanIntersect();
    void onMove();
    void onRotate();
    void onScale();

    // 网格
    void onGenerateMesh();
    void onRemesh();
    void onCheckMeshQuality();
    void onClearMesh();

    // 求解
    void onAddMaterial();
    void onAddFixedConstraint();
    void onAddForce();
    void onSubmitSolver();
    void onExportInp();

    // 显示
    void onSolidDisplay();
    void onWireframeDisplay();
    void onSolidWireframeDisplay();

private:
    RibbonManager *MManager;

    void buildHomePage();
    void buildGeometryPage();
    void buildMeshPage();
    void buildSolverPage();
    void buildViewPage();
    void buildContextualPages();
};
