///
/// Camera.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_CAMERA_HPP
#define BRAKE_ASSEMBLY_CAMERA_HPP

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace brake_assembly::graphics {

	/**
	 * @brief Projection modes supported by the camera.
	 */
	enum class ProjectionType {
		Perspective,
		Orthographic
	};

	/**
	 * @class Camera
	 * @brief Stores view and projection matrices in a std140 Camera uniform buffer.
	 */
	class Camera {
	public:
		/**
		 * @brief Create and bind a camera buffer using the current OpenGL context.
		 * The initial view is identity. Perspective defaults to 45 degrees, aspect 1,
		 * near 0.01 and far 100. Orthographic defaults to vertical size 1 and the same planes.
		 * @param binding Uniform buffer binding point. Defaults to 0.
		 * @throws std::logic_error If no initialized OpenGL context is current.
		 * @throws std::invalid_argument If the binding point is invalid.
		 * @throws std::runtime_error If buffer creation fails.
		 */
		explicit Camera(GLuint binding = 0);

		/**
		 * @brief Release the buffer while the owning OpenGL context is current.
		 */
		~Camera();

		/**
		 * @brief Disable copying of the owned camera buffer.
		 */
		Camera(const Camera&) = delete;

		/**
		 * @brief Disable copy assignment of the owned camera buffer.
		 */
		Camera& operator=(const Camera&) = delete;

		/**
		 * @brief Disable moving of the owned camera buffer.
		 */
		Camera(Camera&&) = delete;

		/**
		 * @brief Disable move assignment of the owned camera buffer.
		 */
		Camera& operator=(Camera&&) = delete;

		/**
		 * @brief Get the camera position in world coordinates.
		 * @return Const reference to the camera position.
		 */
		const glm::vec3& getPosition(void) const;

		/**
		 * @brief Set the camera position, preserving orientation and updating the view buffer.
		 * @param position Finite position in world coordinates.
		 * @throws std::invalid_argument If any position component is non-finite.
		 */
		void setPosition(const glm::vec3& position);

		/**
		 * @brief Get the orientation mapping camera-local axes to world coordinates.
		 * @return Const reference to the normalized orientation quaternion.
		 */
		const glm::quat& getOrientation(void) const;

		/**
		 * @brief Set and normalize the orientation, preserving position and updating the view buffer.
		 * The camera looks along local -Z with local +Y pointing up.
		 * @param orientation Finite, nonzero orientation quaternion.
		 * @throws std::invalid_argument If the quaternion is zero or non-finite.
		 */
		void setOrientation(const glm::quat& orientation);

		/**
		 * @brief Orient the camera towards a target without changing its position.
		 * @param target Finite target position in world coordinates, distinct from the camera position.
		 * @param up Finite, nonzero world-space up vector, not parallel to the viewing direction.
		 * @throws std::invalid_argument If the target or up vector cannot define a valid orientation.
		 */
		void lookAt(const glm::vec3& target, const glm::vec3& up = glm::vec3(0.0f, 1.0f, 0.0f));

		/**
		 * @brief Get the view matrix.
		 * @return Const reference to the view matrix.
		 */
		const glm::mat4& getViewMatrix(void) const;

		/**
		 * @brief Get the matrix of the active projection mode.
		 * @return Const reference to the projection matrix.
		 */
		const glm::mat4& getProjectionMatrix(void) const;

		/**
		 * @brief Configure perspective projection without changing the active mode.
		 * @param fovDegrees Vertical field of view in degrees, between 0 and 180.
		 * @param nearPlane Positive near clipping distance.
		 * @param farPlane Far clipping distance, greater than nearPlane.
		 * @throws std::invalid_argument If a parameter is non-finite or outside its range.
		 */
		void setPerspective(float fovDegrees, float nearPlane, float farPlane);

		/**
		 * @brief Configure orthographic projection without changing the active mode.
		 * @param verticalSize Positive visible height in world units, centered on the view axis.
		 * @param nearPlane Near clipping distance. Negative values are allowed.
		 * @param farPlane Far clipping distance, greater than nearPlane.
		 * @throws std::invalid_argument If a parameter is non-finite or outside its range.
		 */
		void setOrthographic(float verticalSize, float nearPlane, float farPlane);

		/**
		 * @brief Get the perspective vertical field of view.
		 * @return Field of view in degrees.
		 */
		float getPerspectiveFovDegrees(void) const;

		/**
		 * @brief Get the orthographic visible height in world units.
		 * @return Orthographic vertical size.
		 */
		float getOrthographicSize(void) const;

		/**
		 * @brief Set the orthographic visible height without changing clipping planes or projection mode.
		 * @param verticalSize Finite, positive visible height in world units.
		 * @throws std::invalid_argument If the height is non-finite or not positive.
		 */
		void setOrthographicSize(float verticalSize);

		/**
		 * @brief Switch projection while preserving framing in the plane through a focus point.
		 * Perspective-to-orthographic adjusts visible height. The reverse moves the camera
		 * along its viewing direction, preserving orientation and perspective field of view.
		 * Selecting the current projection leaves the camera unchanged.
		 * @param type Projection type to activate.
		 * @param focusPoint Finite world-space point in front of the camera.
		 * @throws std::invalid_argument If the type or focus point is invalid, or the result is non-finite.
		 */
		void switchProjection(ProjectionType type, const glm::vec3& focusPoint);

		/**
		 * @brief Select the projection mode and update its matrix and buffer data.
		 * @param type Projection mode to activate.
		 * @throws std::invalid_argument If the projection mode is invalid.
		 */
		void setProjectionType(ProjectionType type);

		/**
		 * @brief Get the active projection mode.
		 * @return Active projection type.
		 */
		ProjectionType getProjectionType(void) const;

		/**
		 * @brief Set the width-to-height ratio; update the projection only when the ratio changes.
		 * @param aspectRatio Positive framebuffer width divided by height.
		 * @throws std::invalid_argument If the ratio is non-finite or not positive.
		 */
		void setAspectRatio(float aspectRatio);

		/**
		 * @brief Bind this camera buffer to the binding point chosen at construction.
		 */
		void bind(void) const;

	private:
		/// Uniform buffer storing ViewMatrix followed by ProjectionMatrix.
		GLuint ubo_;
		/// Indexed uniform buffer binding point used by this camera.
		GLuint binding_;
		/// Camera position in world coordinates.
		glm::vec3 position_;
		/// Normalized orientation mapping local camera axes to world coordinates.
		glm::quat orientation_;
		/// World-to-camera transformation matrix.
		glm::mat4 viewMatrix_;
		/// Active projection transformation matrix.
		glm::mat4 projectionMatrix_;
		/// Active projection mode.
		ProjectionType projectionType_;
		/// Framebuffer width-to-height ratio, shared by both projection modes.
		float aspectRatio_;
		/// Perspective vertical field of view in degrees.
		float fovDegrees_;
		/// Perspective near clipping distance.
		float perspectiveNear_;
		/// Perspective far clipping distance.
		float perspectiveFar_;
		/// Orthographic visible height in world units.
		float verticalSize_;
		/// Orthographic near clipping distance.
		float orthographicNear_;
		/// Orthographic far clipping distance.
		float orthographicFar_;

		/**
		 * @brief Derive the view matrix from position and orientation and update its buffer data.
		 */
		void updateView(void);

		/**
		 * @brief Recalculate the active projection matrix and upload it if the buffer exists.
		 */
		void updateProjection(void);

		/**
		 * @brief Upload one matrix while preserving the generic uniform buffer binding.
		 * @param offset Byte offset of the matrix in the camera buffer.
		 * @param matrix Matrix value to upload.
		 */
		void uploadMatrix(GLintptr offset, const glm::mat4& matrix) const;
	};
}

#endif // BRAKE_ASSEMBLY_CAMERA_HPP
