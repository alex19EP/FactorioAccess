# LuaRenderObject

Reference to a single [LuaRendering](runtime:LuaRendering) object.

## Attributes

### id

Unique identifier of this render object.

**Read type:** `uint64`

### type

Type of this object.

**Read type:** `"text"` | `"line"` | `"circle"` | `"rectangle"` | `"arc"` | `"polygon"` | `"sprite"` | `"light"` | `"animation"` | `"bitmap"`

### surface

Surface this object is rendered on.

**Read type:** `LuaSurface`

### time_to_live

Time to live of this object. This will be 0 if the object does not expire.

**Read type:** `uint32`

**Write type:** `uint32`

### blink_interval

Blink interval of this object based on the internal "update tick". When zero, blinking is disabled. For other values, the object will be visible the given number of ticks and then invisible for the same duration. Objects with the same blink interval will blink synchronously. Blink interval of game alerts is 30.

For example, when the interval is 60, the object is visible for 60 ticks and hidden for the next 60.

**Read type:** `uint16`

**Write type:** `uint16`

### forces

Forces for which this object is rendered or `nil` if visible to all forces. Writing `nil` or empty array will make this object visible to all forces.

**Read type:** Array[`LuaForce`]

**Write type:** `ForceSet`

**Optional:** Yes

### players

Players for which this object is visible or `nil` if visible to all players. Writing `nil` or empty array will make this object visible to all players.

**Read type:** Array[`LuaPlayer`] | Array[`PlayerIdentification`]

**Write type:** Array[`LuaPlayer`] | Array[`PlayerIdentification`]

**Optional:** Yes

### visible

If this object is rendered to anyone at all.

**Read type:** `boolean`

**Write type:** `boolean`

### draw_on_ground

If this object is being drawn on the ground, under most entities and sprites.

In [render_mode](runtime:LuaRenderObject::render_mode) == "chart", this value is unused.

**Read type:** `boolean`

**Write type:** `boolean`

**Subclasses:** Text, Line, Circle, Rectangle, Arc, Polygon

### only_in_alt_mode

If this object is only rendered in alt-mode.

**Read type:** `boolean`

**Write type:** `boolean`

### render_mode

Whether the object is rendered in game world or on the chart (map view).

When it is changed, the object is pushed to front of its new group.

**Read type:** `ScriptRenderMode`

**Write type:** `ScriptRenderMode`

### use_target_orientation

If this object uses the target orientation.

**Read type:** `boolean`

**Write type:** `boolean`

**Subclasses:** Sprite, Polygon, Animation, Bitmap

### tall

If this render object will be translucent when "Hide tall entities" mode is active.

**Read type:** `boolean`

**Write type:** `boolean`

### color

Color or tint of the object.

**Read type:** `Color`

**Write type:** `Color`

**Subclasses:** Text, Line, Circle, Rectangle, Arc, Polygon, Sprite, Light, Animation, Bitmap

### width

Width of the object. Value is in pixels (32 per tile).

**Read type:** `float`

**Write type:** `float`

**Subclasses:** Line, Circle, Rectangle

### from

Where this line is drawn from.

**Read type:** `ScriptRenderTarget`

**Write type:** `ScriptRenderTarget`

**Subclasses:** Line

### to

Where this line is drawn to.

**Read type:** `ScriptRenderTarget`

**Write type:** `ScriptRenderTarget`

**Subclasses:** Line

### dash_length

Dash length of this line.

**Read type:** `double`

**Write type:** `double`

**Subclasses:** Line

### gap_length

Length of the gaps in this line.

**Read type:** `double`

**Write type:** `double`

**Subclasses:** Line

### dash_offset

Starting offset to apply to dashes of this line. Cannot be greater than dash_length + gap_length.

**Read type:** `double`

**Write type:** `double`

**Subclasses:** Line

### target

Where this object is drawn.

Polygon vertices that are set to an entity will ignore this.

**Read type:** `ScriptRenderTarget`

**Write type:** `ScriptRenderTarget`

**Subclasses:** Text, Circle, Arc, Polygon, Sprite, Light, Animation, Bitmap

### orientation

Orientation of this object.

Polygon vertices that are set to an entity will ignore this.

**Read type:** `RealOrientation`

**Write type:** `RealOrientation`

**Subclasses:** Text, Polygon, Sprite, Light, Animation, Bitmap

### scale

Scale of the text or light.

**Read type:** `double`

**Write type:** `double`

**Subclasses:** Text, Light

### text

Text that is displayed by this text object.

**Read type:** `LocalisedString`

**Write type:** `LocalisedString`

**Subclasses:** Text

### font

Font of this text.

**Read type:** `string`

**Write type:** `string`

**Subclasses:** Text

### alignment

Alignment of this text.

**Read type:** `TextAlign`

**Write type:** `TextAlign`

**Subclasses:** Text

### vertical_alignment

Vertical alignment of this text.

**Read type:** `VerticalTextAlign`

**Write type:** `VerticalTextAlign`

**Subclasses:** Text

### scale_with_zoom

If this text scales with player zoom.

**Read type:** `boolean`

**Write type:** `boolean`

**Subclasses:** Text

### use_rich_text

If this text parses rich text tags.

**Read type:** `boolean`

**Write type:** `boolean`

**Subclasses:** Text

### filled

If this circle or rectangle is filled.

**Read type:** `boolean`

**Write type:** `boolean`

**Subclasses:** Circle, Rectangle

### radius

Radius of this circle.

**Read type:** `double`

**Write type:** `double`

**Subclasses:** Circle

### left_top

Where top left corner of this rectangle is drawn.

**Read type:** `ScriptRenderTarget`

**Write type:** `ScriptRenderTarget`

**Subclasses:** Rectangle

### right_bottom

Where bottom right corner of this rectangle is drawn.

**Read type:** `ScriptRenderTarget`

**Write type:** `ScriptRenderTarget`

**Subclasses:** Rectangle

### max_radius

Radius of the outer edge of this arc.

**Read type:** `double`

**Write type:** `double`

**Subclasses:** Arc

### min_radius

Radius of the inner edge of this arc.

**Read type:** `double`

**Write type:** `double`

**Subclasses:** Arc

### start_angle

Where this arc starts. Angle in radian.

**Read type:** `float`

**Write type:** `float`

**Subclasses:** Arc

### angle

Angle of this arc. Angle in radian.

**Read type:** `float`

**Write type:** `float`

**Subclasses:** Arc

### vertices

Vertices of this polygon.

**Read type:** Array[`ScriptRenderTarget`]

**Write type:** Array[`ScriptRenderTarget`]

**Subclasses:** Polygon

### sprite

Sprite of the sprite or light.

**Read type:** `SpritePath`

**Write type:** `SpritePath`

**Subclasses:** Sprite, Light

### x_scale

Horizontal scale of this object. Write operation requires a valid number and clears `sprite_width`.

**Read type:** `double`

**Write type:** `double`

**Optional:** Yes

**Subclasses:** Sprite, Animation, Bitmap

### y_scale

Vertical scale of this object. Write operation requires a valid number and clears `sprite_height`.

**Read type:** `double`

**Write type:** `double`

**Optional:** Yes

**Subclasses:** Sprite, Animation, Bitmap

### sprite_width

Width of this object in tiles. If set, the picture is stretched to this width regardless of its original size. `nil` if `x_scale` is set. Writing requires a number greater than 0 and clears `x_scale`.

**Read type:** `double`

**Write type:** `double`

**Optional:** Yes

**Subclasses:** Sprite, Animation, Bitmap

### sprite_height

Height of this object in tiles. If set, the picture is stretched to this height regardless of its original size. `nil` if `y_scale` is set. Writing requires a number greater than 0 and clears `y_scale`.

**Read type:** `double`

**Write type:** `double`

**Optional:** Yes

**Subclasses:** Sprite, Animation, Bitmap

### render_layer

Render layer of this object.

**Read type:** `RenderLayer`

**Write type:** `RenderLayer`

**Subclasses:** Sprite, Animation, Bitmap

### orientation_target

Target to which this object rotates so that it faces the target. Note that `orientation` is still applied to the object. Writing `nil` will clear the orientation_target. `nil` if no target.

Polygon vertices that are set to an entity will ignore this.

**Read type:** `ScriptRenderTarget`

**Write type:** `ScriptRenderTarget`

**Optional:** Yes

**Subclasses:** Polygon, Sprite, Animation, Bitmap

### oriented_offset

Offsets the center of this object if `orientation_target` is given. This offset will rotate together with the object.

**Read type:** `Vector`

**Write type:** `Vector`

**Subclasses:** Sprite, Animation, Bitmap

### light_mode

Whether this object should be rendered as a sprite, light or both at once.

**Read type:** `ScriptSpriteLightMode`

**Write type:** `ScriptSpriteLightMode`

**Subclasses:** Sprite, Animation, Bitmap

### intensity

Intensity of this light.

**Read type:** `float`

**Write type:** `float`

**Subclasses:** Light

### minimum_darkness

Minimum darkness at which this light is rendered.

**Read type:** `float`

**Write type:** `float`

**Subclasses:** Light

### oriented

If this light is rendered with the same orientation as the target entity. Note that `orientation` is still applied to the sprite.

**Read type:** `boolean`

**Write type:** `boolean`

**Subclasses:** Light

### animation

Name of the [AnimationPrototype](prototype:AnimationPrototype) or [RotatedAnimationPrototype](prototype:RotatedAnimationPrototype) of this animation.

**Read type:** `string`

**Write type:** `string`

**Subclasses:** Animation

### animation_speed

Animation speed of this animation, in frames per tick. It is multiplied by [animation speed](prototype:AnimationPrototype::animation_speed) of the selected animation prototype. Changing speed will update `animation_offset`, so that the current `animation_frame` stays the same. Set it to 0 if you want to pause the animation.

**Read type:** `double`

**Write type:** `double`

**Subclasses:** Animation

### animation_offset

Animation offset of this animation, in frames. Relative to game tick 0. This means the current animation frame is `((tick * speed) + animation_offset) % frame_count` with speed defined as [LuaRenderObject::animation_speed](runtime:LuaRenderObject::animation_speed) multiplied by [AnimationPrototype::animation_speed](prototype:AnimationPrototype::animation_speed).

**Read type:** `double`

**Write type:** `double`

**Subclasses:** Animation

### animation_frame

Current frame of this animation. All writes update `animation_offset` to show the desired frame.

**Read type:** `double`

**Write type:** `double`

**Subclasses:** Animation

### bitmap_width

Physical width of this bitmap in pixels. It may be drawn stretched/scaled using `sprite_width`/`x_scale`.

**Read type:** `uint16`

**Subclasses:** Bitmap

### bitmap_height

Physical height of this bitmap in pixels. It may be drawn stretched/scaled using `sprite_height`/`y_scale`.

**Read type:** `uint16`

**Subclasses:** Bitmap

### bitmap_format

Pixel format of this bitmap.

**Read type:** `ScriptBitmapFormat`

**Subclasses:** Bitmap

### pixels

Raw pixels of this bitmap in `bitmap_format` format, in rows from top to bottom, each row from left to right.

**Read type:** `string`

**Subclasses:** Bitmap

### valid

Is this object valid? This Lua object holds a reference to an object within the game engine. It is possible that the game-engine object is removed whilst a mod still holds the corresponding Lua object. If that happens, the object becomes invalid, i.e. this attribute will be `false`. Mods are advised to check for object validity if any change to the game state might have occurred between the creation of the Lua object and its access.

**Read type:** `boolean`

### object_name

The class name of this object. Available even when `valid` is false. For LuaStruct objects it may also be suffixed with a dotted path to a member of the struct.

**Read type:** `string`

## Methods

### destroy

Destroys this object. Does not error when the object is invalid.

### bring_to_front

Reorder this object so that it is drawn in front of the already existing objects.

### move_to_back

Reorder this object so that it is drawn in the back of the already existing objects.

### set_dashes

Set the length of the dashes and the length of the gaps in this line.

**Parameters:**

- `dash_length` `double`
- `gap_length` `double`

### set_corners

Set the corners of the rectangle with this id.

**Parameters:**

- `left_top` `ScriptRenderTarget`
- `right_bottom` `ScriptRenderTarget`

### set_bitmap_data

Replace the pixels and resize this bitmap. The bitmap stays centered on its target.

**Parameters:**

- `bitmap_width` `uint16` - Width of the bitmap in pixels. At most 2048.
- `bitmap_height` `uint16` - Height of the bitmap in pixels. At most 2048.
- `bitmap_format` `ScriptBitmapFormat` - Format of `pixels` data.
- `pixels` `string` - Pixels in rows from top to bottom, each row from left to right.

