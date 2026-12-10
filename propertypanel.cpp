#include "propertypanel.h"
#include "commands/history.h"
#include "commands/setproperty.h"
#include "container.h"
#include "objects.h"
#include "paintbox.h"
#include "stateindex.h"
#include <QCheckBox>
#include <QColorDialog>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QMetaProperty>
#include <QPushButton>
#include <QSignalBlocker>

PropertyPanel::PropertyPanel(Container& state, History& command_history, const PaintBox& paint_box, QWidget* parent):
    QWidget(parent), state(state), command_history(command_history), paint_box(paint_box), form(new QFormLayout(this)), message(new QLabel(this)){
        setObjectName(QStringLiteral("property_panel"));
        setMinimumWidth(210);
        message->setWordWrap(true);
        form->addRow(message);
        state.subscribe(*this);
        stateUpdated(state);
}

PropertyPanel::~PropertyPanel(){
    state.unsubscribe(*this);
}

void PropertyPanel::stateUpdated(const Container&){
    const auto selected_objects = state.getSelectedNodes();
    Object* selected_object = selected_objects.size() == 1? selected_objects.front(): nullptr;
    if (selected_object != current_object || (!selected_object && !properties.isEmpty())){
        rebuild(selected_object);
    }
    if (selected_object){
        const StateIndex index_array(state.getContainer());
        message->setText(index_array.get_root(selected_object->getId()) == selected_object? QString(): QStringLiteral("Изменения свойств применяются ко всей группе"));
        getValuesFromObject();
    } else{
        message->setText(QStringLiteral("Выберите только один объект"));
    }
}

void PropertyPanel::rebuild(Object* object){
    while (form->rowCount() > 1){
        auto row = form->takeRow(1);
        for (QLayoutItem* item: {row.labelItem, row.fieldItem}){
            if (item){
                const QSignalBlocker blocker(item->widget());
                item->widget()->hide();
                item->widget()->deleteLater();
                delete item;
            }
        }
    }
    properties.clear();
    current_object = object;
    if (!current_object){
        return;
    }

    const QMetaObject* meta_data = current_object->metaObject();
    for (int i = Object::staticMetaObject.propertyOffset(); i<meta_data->propertyCount(); ++i){
        const QMetaProperty current_property = meta_data->property(i);
        const QByteArray name = current_property.name();
        const int label_index = meta_data->indexOfClassInfo(current_property.name());
        const QString label = label_index >= 0? QString::fromUtf8(meta_data->classInfo(label_index).value()): QString::fromLatin1(current_property.name());
        QWidget* editor = createPropertyWidget(current_property);
        editor->setObjectName(QString::fromLatin1(name));
        form->addRow(label, editor);
        properties.insert(name, editor);
    }
}

QWidget* PropertyPanel::createPropertyWidget(const QMetaProperty& current_property){
    const QByteArray name = current_property.name();
    if (current_property.isWritable() && current_property.userType() == QMetaType::Bool){
        auto* editor = new QCheckBox(this);
        connect(editor, &QCheckBox::toggled, this, [this, name](bool check_flag){applyChange(name, check_flag);});
        return editor;
    }
    if (current_property.isWritable() && current_property.userType() == QMetaType::Double || current_property.userType() == QMetaType::Float){
        auto* editor = new QDoubleSpinBox(this);
        editor->setRange(-1000000, 1000000);
        editor->setDecimals(2);
        editor->setKeyboardTracking(false);
        connect(editor, qOverload<double>(&QDoubleSpinBox::valueChanged), this, [this, name](double value){applyChange(name, value);});
        return editor;
    }
    if (current_property.isWritable() && current_property.userType() == QMetaType::QColor){
        auto* editor = new QPushButton(this);
        connect(editor, &QPushButton::clicked, this, [this, name, editor]{
            const QPointer<Object> edited_object = current_object;
            const QColor current_color = editor->property("display_color").value<QColor>();
            const QColor new_color = QColorDialog::getColor(current_color.isValid()? current_color: QColor(Qt::white), this, QStringLiteral("Цвет"), QColorDialog::ShowAlphaChannel);
            if (new_color.isValid() && edited_object && current_object==edited_object){
                applyChange(name, new_color);
            }
        });
        return editor;
    }
    auto* label = new QLabel(this);
    label->setWordWrap(true);
    label->setTextInteractionFlags(Qt::TextSelectableByMouse);
    return label;
}

void PropertyPanel::getValuesFromObject(){
    for (auto it = properties.cbegin(); it != properties.cend(); ++it){
        const QSignalBlocker blocker(it.value());
        const QVariant value = current_object->property(it.key().constData());
        if (auto* check_box = qobject_cast<QCheckBox*>(it.value())){
            check_box->setChecked(value.toBool());
        } else if(auto* spin_box = qobject_cast<QDoubleSpinBox*>(it.value())){
            spin_box->setValue(value.toDouble());
        } else if(auto* button = qobject_cast<QPushButton*>(it.value())){
            const QColor color = value.value<QColor>();
            button->setProperty("display_color", color);
            button->setText(color.isValid()? color.name(): QStringLiteral("Разные цвета")); 
        } else if(auto* label = qobject_cast<QLabel*>(it.value())){
            label->setText(value.toString());
        }
    }
}

void PropertyPanel::applyChange(const QByteArray& property_name, const QVariant& new_property_value){
    if (!current_object){
        return;
    }
    if (!command_history.execute(std::make_unique<SetProperty>(state, current_object->getId(), property_name, new_property_value, paint_box.getBorders()))){
        getValuesFromObject();
        message->setText(QStringLiteral("Введено недопустимое значение"));
    }
}
