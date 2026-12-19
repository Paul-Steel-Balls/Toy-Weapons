import unreal as u
edit = u.MaterialEditingLibrary
assets = u.EditorAssetLibrary

def create(name, sky=False):
    path = '/Game/Illuminations/' + name
    if assets.does_asset_exist(path):
        print('Keeping existing ' + path)
        return
    m = u.AssetToolsHelpers.get_asset_tools().create_asset(name, '/Game/Illuminations', u.Material, u.MaterialFactoryNew())
    m.set_editor_property('shading_model',u.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property('two_sided',True)
    edit.set_material_usage(m,u.MaterialUsage.MATUSAGE_INSTANCED_STATIC_MESHES)
    def node(kind,x,y):
        return edit.create_material_expression(m,kind,x,y)
    color=node(u.MaterialExpressionVectorParameter,-600,-150)
    color.set_editor_property('parameter_name','Color')
    color.set_editor_property('default_value',u.LinearColor(1,0.5,0.15,1))
    final=color
    if sky:
        tex=node(u.MaterialExpressionTextureSampleParameter2D,-620,120)
        tex.set_editor_property('parameter_name','Panorama')
        tex.set_editor_property('texture',assets.load_asset('/Engine/EngineResources/WhiteSquareTexture'))
        final=node(u.MaterialExpressionMultiply,-250,0)
        edit.connect_material_expressions(color,'',final,'A')
        edit.connect_material_expressions(tex,'RGB',final,'B')
    edit.connect_material_property(final,'',u.MaterialProperty.MP_EMISSIVE_COLOR)

    assert assets.save_loaded_asset(m,False)
    print('Saved '+path)
create('M_Lantern')
create('M_Firmament',True)

# A single lit surface from the shallow lagoons to the snowy ridge lines.
def relief():
    path='/Game/Illuminations/M_Relief'
    if assets.does_asset_exist(path):
        return
    m=u.AssetToolsHelpers.get_asset_tools().create_asset('M_Relief','/Game/Illuminations',u.Material,u.MaterialFactoryNew())
    def node(kind,x,y):
        return edit.create_material_expression(m,kind,x,y)
    paint=node(u.MaterialExpressionVertexColor,-640,-180)
    edit.connect_material_property(paint,'',u.MaterialProperty.MP_BASE_COLOR)
    edit.connect_material_property(paint,'A',u.MaterialProperty.MP_ROUGHNESS)
    rim=node(u.MaterialExpressionFresnel,-640,80)
    rim.set_editor_property('exponent',4.0)
    rim.set_editor_property('base_reflect_fraction',0.0)
    air=node(u.MaterialExpressionConstant3Vector,-640,260)
    air.set_editor_property('constant',u.LinearColor(.10,.38,.65,1))
    tint=node(u.MaterialExpressionMultiply,-320,100)
    edit.connect_material_expressions(air,'',tint,'A')
    edit.connect_material_expressions(rim,'',tint,'B')
    edit.connect_material_property(tint,'',u.MaterialProperty.MP_EMISSIVE_COLOR)
    # Compile on first rendered launch, as the bake runs without a GPU.
    assert assets.save_loaded_asset(m,False)
relief()
