#include "AppController.h"
#include "../ribbon/RibbonBar.h"
#include "../ribbon/RibbonManager.h"
#include <QAction>
#include <QDebug>
#include <QKeySequence>
#include <QMenu>

namespace {
template <typename Receiver, typename SlotFunc>
QAction *createAction(Receiver *receiver,
                      const QString &text,
                      SlotFunc slot,
                      const QString &toolTip = QString(),
                      const QKeySequence &shortcut = {})
{
    auto *action = new QAction(text, receiver);
    action->setToolTip(toolTip.isEmpty() ? text : toolTip);
    if (!shortcut.isEmpty())
        action->setShortcut(shortcut);

    QObject::connect(action, &QAction::triggered, receiver, slot);
    return action;
}
}

AppController::AppController(RibbonManager *Manager, QObject *parent)
    : QObject(parent), MManager(Manager)
{
    buildHomePage();
    buildGeometryPage();
    buildMeshPage();
    buildSolverPage();
    buildViewPage();
    buildContextualPages();
}

void AppController::buildHomePage()
{
    const QString Page = QString::fromUtf8(u8"主页");

    auto *newAction = createAction(this, QString::fromUtf8(u8"新建"), &AppController::onNewFile,
                                   QString::fromUtf8(u8"新建文件"), QKeySequence::New);
    auto *openAction = createAction(this, QString::fromUtf8(u8"打开"), &AppController::onOpenFile,
                                    QString::fromUtf8(u8"打开文件"), QKeySequence::Open);
    auto *saveAction = createAction(this, QString::fromUtf8(u8"保存"), &AppController::onSaveFile,
                                    QString::fromUtf8(u8"保存文件"), QKeySequence::Save);

    MManager->addAction(Page, QString::fromUtf8(u8"文件"), newAction);
    MManager->addAction(Page, QString::fromUtf8(u8"文件"), openAction);
    MManager->addAction(Page, QString::fromUtf8(u8"文件"), saveAction);

    auto *fileMenu = new QMenu(MManager->ribbonBar());
    fileMenu->addAction(newAction);
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    MManager->ribbonBar()->setApplicationMenu(fileMenu);
    MManager->ribbonBar()->setApplicationButtonText(QString::fromUtf8(u8"文件"));

    MManager->addAction(Page, QString::fromUtf8(u8"撤销/重做"),
                        createAction(this, QString::fromUtf8(u8"撤销"), &AppController::onUndo,
                                     QString::fromUtf8(u8"撤销上一步"), QKeySequence::Undo));
    MManager->addAction(Page, QString::fromUtf8(u8"撤销/重做"),
                        createAction(this, QString::fromUtf8(u8"重做"), &AppController::onRedo,
                                     QString::fromUtf8(u8"恢复上一步"), QKeySequence::Redo));

    MManager->addAction(Page, QString::fromUtf8(u8"剪贴板"),
                        createAction(this, QString::fromUtf8(u8"复制"), &AppController::onCopy,
                                     QString::fromUtf8(u8"复制选中内容"), QKeySequence::Copy),
                        false);
    MManager->addAction(Page, QString::fromUtf8(u8"剪贴板"),
                        createAction(this, QString::fromUtf8(u8"粘贴"), &AppController::onPaste,
                                     QString::fromUtf8(u8"粘贴内容"), QKeySequence::Paste),
                        false);
    MManager->addAction(Page, QString::fromUtf8(u8"剪贴板"),
                        createAction(this, QString::fromUtf8(u8"剪切"), &AppController::onCut,
                                     QString::fromUtf8(u8"剪切选中内容"), QKeySequence::Cut),
                        false);

    MManager->addAction(Page, QString::fromUtf8(u8"视图"),
                        createAction(this, QString::fromUtf8(u8"适合窗口"), &AppController::onFitAll));
    MManager->addAction(Page, QString::fromUtf8(u8"视图"),
                        createAction(this, QString::fromUtf8(u8"前视图"), &AppController::onFrontView),
                        false);
    MManager->addAction(Page, QString::fromUtf8(u8"视图"),
                        createAction(this, QString::fromUtf8(u8"俯视图"), &AppController::onTopView),
                        false);
    MManager->addAction(Page, QString::fromUtf8(u8"视图"),
                        createAction(this, QString::fromUtf8(u8"等轴测"), &AppController::onIsometricView),
                        false);
}

void AppController::buildGeometryPage()
{
    const QString Page = QString::fromUtf8(u8"几何");

    auto *boxAction = createAction(this, QString::fromUtf8(u8"长方体"), &AppController::onCreateBox);
    MManager->addAction(Page, QString::fromUtf8(u8"基本体"), boxAction);

    MManager->addAction(Page, QString::fromUtf8(u8"布尔运算"),
                        createAction(this, QString::fromUtf8(u8"并集"), &AppController::onBooleanUnion));
    MManager->addAction(Page, QString::fromUtf8(u8"布尔运算"),
                        createAction(this, QString::fromUtf8(u8"差集"), &AppController::onBooleanCut));
    MManager->addAction(Page, QString::fromUtf8(u8"布尔运算"),
                        createAction(this, QString::fromUtf8(u8"交集"), &AppController::onBooleanIntersect));

    MManager->addAction(Page, QString::fromUtf8(u8"变换"),
                        createAction(this, QString::fromUtf8(u8"移动"), &AppController::onMove));
    MManager->addAction(Page, QString::fromUtf8(u8"变换"),
                        createAction(this, QString::fromUtf8(u8"旋转"), &AppController::onRotate));
    MManager->addAction(Page, QString::fromUtf8(u8"变换"),
                        createAction(this, QString::fromUtf8(u8"缩放"), &AppController::onScale));
}

void AppController::buildMeshPage()
{
    const QString Page = QString::fromUtf8(u8"网格");

    MManager->addAction(Page, QString::fromUtf8(u8"网格生成"),
                        createAction(this, QString::fromUtf8(u8"生成网格"), &AppController::onGenerateMesh));
    MManager->addAction(Page, QString::fromUtf8(u8"网格生成"),
                        createAction(this, QString::fromUtf8(u8"重新网格化"), &AppController::onRemesh));

    MManager->addAction(Page, QString::fromUtf8(u8"质量检查"),
                        createAction(this, QString::fromUtf8(u8"检查质量"), &AppController::onCheckMeshQuality));
    MManager->addAction(Page, QString::fromUtf8(u8"质量检查"),
                        createAction(this, QString::fromUtf8(u8"清除网格"), &AppController::onClearMesh),
                        false);
}

void AppController::buildSolverPage()
{
    const QString Page = QString::fromUtf8(u8"求解");

    MManager->addAction(Page, QString::fromUtf8(u8"材料"),
                        createAction(this, QString::fromUtf8(u8"添加材料"), &AppController::onAddMaterial));

    MManager->addAction(Page, QString::fromUtf8(u8"边界条件"),
                        createAction(this, QString::fromUtf8(u8"固定约束"), &AppController::onAddFixedConstraint));
    MManager->addAction(Page, QString::fromUtf8(u8"边界条件"),
                        createAction(this, QString::fromUtf8(u8"集中力"), &AppController::onAddForce),
                        false);

    MManager->addAction(Page, QString::fromUtf8(u8"求解"),
                        createAction(this, QString::fromUtf8(u8"提交求解"), &AppController::onSubmitSolver));
    MManager->addAction(Page, QString::fromUtf8(u8"求解"),
                        createAction(this, QString::fromUtf8(u8"导出 INP"), &AppController::onExportInp),
                        false);
}

void AppController::buildViewPage()
{
    const QString Page = QString::fromUtf8(u8"视图");

    MManager->addAction(Page, QString::fromUtf8(u8"显示模式"),
                        createAction(this, QString::fromUtf8(u8"实体"), &AppController::onSolidDisplay));
    MManager->addAction(Page, QString::fromUtf8(u8"显示模式"),
                        createAction(this, QString::fromUtf8(u8"线框"), &AppController::onWireframeDisplay));
    MManager->addAction(Page, QString::fromUtf8(u8"显示模式"),
                        createAction(this, QString::fromUtf8(u8"实体+线框"), &AppController::onSolidWireframeDisplay));
}

void AppController::buildContextualPages()
{
    MManager->contextualPage(QString::fromUtf8(u8"几何工具"), QColor(0xFF, 0x8C, 0x00));
    MManager->addAction(QString::fromUtf8(u8"几何工具"), QString::fromUtf8(u8"编辑"),
                        createAction(this, QString::fromUtf8(u8"编辑参数"), &AppController::onCreateBox));
    MManager->addAction(QString::fromUtf8(u8"几何工具"), QString::fromUtf8(u8"编辑"),
                        createAction(this, QString::fromUtf8(u8"重命名"), &AppController::onOpenFile),
                        false);
    MManager->addAction(QString::fromUtf8(u8"几何工具"), QString::fromUtf8(u8"编辑"),
                        createAction(this, QString::fromUtf8(u8"删除"), &AppController::onCut),
                        false);

    MManager->contextualPage(QString::fromUtf8(u8"网格工具"), QColor(0x00, 0x7A, 0x33));
    MManager->addAction(QString::fromUtf8(u8"网格工具"), QString::fromUtf8(u8"选择"),
                        createAction(this, QString::fromUtf8(u8"选择节点"), &AppController::onGenerateMesh));
    MManager->addAction(QString::fromUtf8(u8"网格工具"), QString::fromUtf8(u8"选择"),
                        createAction(this, QString::fromUtf8(u8"选择单元"), &AppController::onCheckMeshQuality));

    MManager->contextualPage(QString::fromUtf8(u8"结果后处理"), QColor(0x8B, 0x00, 0x8B));
    MManager->addAction(QString::fromUtf8(u8"结果后处理"), QString::fromUtf8(u8"云图"),
                        createAction(this, QString::fromUtf8(u8"应力云图"), &AppController::onSolidDisplay));
    MManager->addAction(QString::fromUtf8(u8"结果后处理"), QString::fromUtf8(u8"云图"),
                        createAction(this, QString::fromUtf8(u8"位移云图"), &AppController::onWireframeDisplay));
}

void AppController::onNewFile() { qDebug() << QString::fromUtf8(u8"新建文件"); }
void AppController::onOpenFile() { qDebug() << QString::fromUtf8(u8"打开文件"); }
void AppController::onSaveFile() { qDebug() << QString::fromUtf8(u8"保存文件"); }
void AppController::onUndo() { qDebug() << QString::fromUtf8(u8"撤销"); }
void AppController::onRedo() { qDebug() << QString::fromUtf8(u8"重做"); }
void AppController::onCopy() { qDebug() << QString::fromUtf8(u8"复制"); }
void AppController::onPaste() { qDebug() << QString::fromUtf8(u8"粘贴"); }
void AppController::onCut() { qDebug() << QString::fromUtf8(u8"剪切"); }
void AppController::onFitAll() { qDebug() << QString::fromUtf8(u8"适合窗口"); }
void AppController::onFrontView() { qDebug() << QString::fromUtf8(u8"前视图"); }
void AppController::onTopView() { qDebug() << QString::fromUtf8(u8"俯视图"); }
void AppController::onIsometricView() { qDebug() << QString::fromUtf8(u8"等轴测"); }
void AppController::onCreateBox() { qDebug() << QString::fromUtf8(u8"创建长方体"); }
void AppController::onCreateCylinder() { qDebug() << QString::fromUtf8(u8"创建圆柱体"); }
void AppController::onCreateSphere() { qDebug() << QString::fromUtf8(u8"创建球体"); }
void AppController::onBooleanUnion() { qDebug() << QString::fromUtf8(u8"布尔并集"); }
void AppController::onBooleanCut() { qDebug() << QString::fromUtf8(u8"布尔差集"); }
void AppController::onBooleanIntersect() { qDebug() << QString::fromUtf8(u8"布尔交集"); }
void AppController::onMove() { qDebug() << QString::fromUtf8(u8"移动"); }
void AppController::onRotate() { qDebug() << QString::fromUtf8(u8"旋转"); }
void AppController::onScale() { qDebug() << QString::fromUtf8(u8"缩放"); }
void AppController::onGenerateMesh() { qDebug() << QString::fromUtf8(u8"生成网格"); }
void AppController::onRemesh() { qDebug() << QString::fromUtf8(u8"重新网格化"); }
void AppController::onCheckMeshQuality() { qDebug() << QString::fromUtf8(u8"检查网格质量"); }
void AppController::onClearMesh() { qDebug() << QString::fromUtf8(u8"清除网格"); }
void AppController::onAddMaterial() { qDebug() << QString::fromUtf8(u8"添加材料"); }
void AppController::onAddFixedConstraint() { qDebug() << QString::fromUtf8(u8"固定约束"); }
void AppController::onAddForce() { qDebug() << QString::fromUtf8(u8"集中力"); }
void AppController::onSubmitSolver() { qDebug() << QString::fromUtf8(u8"提交求解"); }
void AppController::onExportInp() { qDebug() << QString::fromUtf8(u8"导出 INP"); }
void AppController::onSolidDisplay() { qDebug() << QString::fromUtf8(u8"实体显示"); }
void AppController::onWireframeDisplay() { qDebug() << QString::fromUtf8(u8"线框显示"); }
void AppController::onSolidWireframeDisplay() { qDebug() << QString::fromUtf8(u8"实体+线框"); }
