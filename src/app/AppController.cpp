#include "AppController.h"
#include "../ribbon/RibbonBar.h"
#include "../ribbon/RibbonPage.h"
#include "../ribbon/RibbonGroup.h"
#include "../ribbon/RibbonButton.h"
#include "../ribbon/RibbonSplitButton.h"
#include <QDebug>
#include <QMessageBox>

AppController::AppController(RibbonBar *ribbon, QObject *parent)
    : QObject(parent), m_ribbon(ribbon)
{
    buildHomePage(ribbon->addPage("主页"));
    buildGeometryPage(ribbon->addPage("几何"));
    buildMeshPage(ribbon->addPage("网格"));
    buildSolverPage(ribbon->addPage("求解"));
    buildViewPage(ribbon->addPage("视图"));
    buildContextualPages();
}

// ── 主页 ──────────────────────────────────────────────────────────────────────
void AppController::buildHomePage(RibbonPage *page)
{
    RibbonGroup *undoGroup = page->addGroup("撤销/重做");
    connect(undoGroup->addLargeButton(QIcon(), "撤销"), &RibbonButton::clicked, this, &AppController::onUndo);
    connect(undoGroup->addLargeButton(QIcon(), "重做"), &RibbonButton::clicked, this, &AppController::onRedo);

    RibbonGroup *clipGroup = page->addGroup("剪贴板");
    connect(clipGroup->addSmallButton(QIcon(), "复制"), &RibbonButton::clicked, this, &AppController::onCopy);
    connect(clipGroup->addSmallButton(QIcon(), "粘贴"), &RibbonButton::clicked, this, &AppController::onPaste);
    connect(clipGroup->addSmallButton(QIcon(), "剪切"), &RibbonButton::clicked, this, &AppController::onCut);

    RibbonGroup *viewGroup = page->addGroup("视图");
    connect(viewGroup->addLargeButton(QIcon(), "适合窗口"), &RibbonButton::clicked, this, &AppController::onFitAll);
    connect(viewGroup->addSmallButton(QIcon(), "前视图"), &RibbonButton::clicked, this, &AppController::onFrontView);
    connect(viewGroup->addSmallButton(QIcon(), "俯视图"), &RibbonButton::clicked, this, &AppController::onTopView);
    connect(viewGroup->addSmallButton(QIcon(), "等轴测"), &RibbonButton::clicked, this, &AppController::onIsometricView);
}

// ── 几何 ──────────────────────────────────────────────────────────────────────
void AppController::buildGeometryPage(RibbonPage *page)
{
    RibbonGroup *primGroup = page->addGroup("基本体");
    connect(primGroup->addLargeButton(QIcon(), "长方体"), &RibbonButton::clicked, this, &AppController::onCreateBox);
    connect(primGroup->addLargeButton(QIcon(), "圆柱体"), &RibbonButton::clicked, this, &AppController::onCreateCylinder);
    connect(primGroup->addLargeButton(QIcon(), "球体"),   &RibbonButton::clicked, this, &AppController::onCreateSphere);

    RibbonGroup *boolGroup = page->addGroup("布尔运算");
    connect(boolGroup->addLargeButton(QIcon(), "并集"), &RibbonButton::clicked, this, &AppController::onBooleanUnion);
    connect(boolGroup->addLargeButton(QIcon(), "差集"), &RibbonButton::clicked, this, &AppController::onBooleanCut);
    connect(boolGroup->addLargeButton(QIcon(), "交集"), &RibbonButton::clicked, this, &AppController::onBooleanIntersect);

    RibbonGroup *transGroup = page->addGroup("变换");
    connect(transGroup->addLargeButton(QIcon(), "移动"), &RibbonButton::clicked, this, &AppController::onMove);
    connect(transGroup->addLargeButton(QIcon(), "旋转"), &RibbonButton::clicked, this, &AppController::onRotate);
    connect(transGroup->addLargeButton(QIcon(), "缩放"), &RibbonButton::clicked, this, &AppController::onScale);
}

// ── 网格 ──────────────────────────────────────────────────────────────────────
void AppController::buildMeshPage(RibbonPage *page)
{
    RibbonGroup *genGroup = page->addGroup("网格生成");
    connect(genGroup->addLargeButton(QIcon(), "生成网格"),   &RibbonButton::clicked, this, &AppController::onGenerateMesh);
    connect(genGroup->addLargeButton(QIcon(), "重新网格化"), &RibbonButton::clicked, this, &AppController::onRemesh);

    RibbonGroup *qcGroup = page->addGroup("质量检查");
    connect(qcGroup->addLargeButton(QIcon(), "检查质量"), &RibbonButton::clicked, this, &AppController::onCheckMeshQuality);
    connect(qcGroup->addSmallButton(QIcon(), "清除网格"), &RibbonButton::clicked, this, &AppController::onClearMesh);
}

// ── 求解 ──────────────────────────────────────────────────────────────────────
void AppController::buildSolverPage(RibbonPage *page)
{
    RibbonGroup *matGroup = page->addGroup("材料");
    connect(matGroup->addLargeButton(QIcon(), "添加材料"), &RibbonButton::clicked, this, &AppController::onAddMaterial);

    RibbonGroup *bcGroup = page->addGroup("边界条件");
    connect(bcGroup->addLargeButton(QIcon(), "固定约束"), &RibbonButton::clicked, this, &AppController::onAddFixedConstraint);
    connect(bcGroup->addSmallButton(QIcon(), "集中力"),   &RibbonButton::clicked, this, &AppController::onAddForce);

    RibbonGroup *solveGroup = page->addGroup("求解");
    connect(solveGroup->addLargeButton(QIcon(), "提交求解"), &RibbonButton::clicked, this, &AppController::onSubmitSolver);
    connect(solveGroup->addSmallButton(QIcon(), "导出INP"),  &RibbonButton::clicked, this, &AppController::onExportInp);
}

// ── 视图 ──────────────────────────────────────────────────────────────────────
void AppController::buildViewPage(RibbonPage *page)
{
    RibbonGroup *dispGroup = page->addGroup("显示模式");
    connect(dispGroup->addLargeButton(QIcon(), "实体"),       &RibbonButton::clicked, this, &AppController::onSolidDisplay);
    connect(dispGroup->addLargeButton(QIcon(), "线框"),       &RibbonButton::clicked, this, &AppController::onWireframeDisplay);
    connect(dispGroup->addLargeButton(QIcon(), "实体+线框"),  &RibbonButton::clicked, this, &AppController::onSolidWireframeDisplay);
}

// ── 上下文 Tab ────────────────────────────────────────────────────────────────
void AppController::buildContextualPages()
{
    // 几何工具（橙色）
    RibbonPage *geoCtx = m_ribbon->addContextualPage("几何工具", QColor(0xFF, 0x8C, 0x00));
    RibbonGroup *editGroup = geoCtx->addGroup("编辑");
    editGroup->addLargeButton(QIcon(), "编辑参数");
    editGroup->addSmallButton(QIcon(), "重命名");
    editGroup->addSmallButton(QIcon(), "删除");

    // 网格工具（绿色）
    RibbonPage *meshCtx = m_ribbon->addContextualPage("网格工具", QColor(0x00, 0x7A, 0x33));
    RibbonGroup *selGroup = meshCtx->addGroup("选择");
    selGroup->addLargeButton(QIcon(), "选择节点");
    selGroup->addLargeButton(QIcon(), "选择单元");

    // 结果后处理（紫色）
    RibbonPage *resCtx = m_ribbon->addContextualPage("结果后处理", QColor(0x8B, 0x00, 0x8B));
    RibbonGroup *contourGroup = resCtx->addGroup("云图");
    contourGroup->addLargeButton(QIcon(), "应力云图");
    contourGroup->addLargeButton(QIcon(), "位移云图");
}

// ── 槽函数（示例实现）────────────────────────────────────────────────────────
void AppController::onNewFile()       { qDebug() << "新建文件"; }
void AppController::onOpenFile()      { qDebug() << "打开文件"; }
void AppController::onSaveFile()      { qDebug() << "保存文件"; }
void AppController::onUndo()          { qDebug() << "撤销"; }
void AppController::onRedo()          { qDebug() << "重做"; }
void AppController::onCopy()          { qDebug() << "复制"; }
void AppController::onPaste()         { qDebug() << "粘贴"; }
void AppController::onCut()           { qDebug() << "剪切"; }
void AppController::onFitAll()        { qDebug() << "适合窗口"; }
void AppController::onFrontView()     { qDebug() << "前视图"; }
void AppController::onTopView()       { qDebug() << "俯视图"; }
void AppController::onIsometricView() { qDebug() << "等轴测"; }
void AppController::onCreateBox()     { qDebug() << "创建长方体"; }
void AppController::onCreateCylinder(){ qDebug() << "创建圆柱体"; }
void AppController::onCreateSphere()  { qDebug() << "创建球体"; }
void AppController::onBooleanUnion()  { qDebug() << "布尔并集"; }
void AppController::onBooleanCut()    { qDebug() << "布尔差集"; }
void AppController::onBooleanIntersect(){ qDebug() << "布尔交集"; }
void AppController::onMove()          { qDebug() << "移动"; }
void AppController::onRotate()        { qDebug() << "旋转"; }
void AppController::onScale()         { qDebug() << "缩放"; }
void AppController::onGenerateMesh()  { qDebug() << "生成网格"; }
void AppController::onRemesh()        { qDebug() << "重新网格化"; }
void AppController::onCheckMeshQuality(){ qDebug() << "检查网格质量"; }
void AppController::onClearMesh()     { qDebug() << "清除网格"; }
void AppController::onAddMaterial()   { qDebug() << "添加材料"; }
void AppController::onAddFixedConstraint(){ qDebug() << "固定约束"; }
void AppController::onAddForce()      { qDebug() << "集中力"; }
void AppController::onSubmitSolver()  { qDebug() << "提交求解"; }
void AppController::onExportInp()     { qDebug() << "导出INP"; }
void AppController::onSolidDisplay()  { qDebug() << "实体显示"; }
void AppController::onWireframeDisplay(){ qDebug() << "线框显示"; }
void AppController::onSolidWireframeDisplay(){ qDebug() << "实体+线框"; }
