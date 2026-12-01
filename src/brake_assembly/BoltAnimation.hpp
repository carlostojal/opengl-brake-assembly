///
/// BoltAnimation.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_BOLT_ANIMATION_HPP
#define BRAKE_ASSEMBLY_BOLT_ANIMATION_HPP

#include "graphics/SceneObject.hpp"
#include "physics/BoltKinematics.hpp"

namespace brake_assembly {

	/**
	 * @class BoltAnimation
	 * @brief Applies independent screw kinematics to a scene object relative to its mounted pose.
	 */
	class BoltAnimation {
	public:
		/**
		 * @brief Capture the object's current local transform as its mounted pose.
		 * @param object Scene object, which must outlive the animation.
		 * @param threadPitch Axial travel per revolution, in scene units.
		 * @param maximumTravel Maximum outward displacement, in scene units.
		 * @param turnsPerSecond Rotational speed in revolutions per second.
		 * @throws std::invalid_argument If the kinematic parameters are invalid.
		 */
		BoltAnimation(graphics::SceneObject& object, double threadPitch,
			double maximumTravel, double turnsPerSecond);

		/**
		 * @brief Reverse the screw target without resetting its current transform.
		 */
		void toggle(void);

		/**
		 * @brief Update the kinematics and derive the local transform from the mounted pose.
		 * @param elapsedSeconds Finite, nonnegative elapsed time in seconds.
		 * @throws std::invalid_argument If elapsed time is negative or non-finite.
		 */
		void update(double elapsedSeconds);

		/**
		 * @brief Inspect the scalar motion state without coupling physics to the scene graph.
		 * @return Const reference to the screw kinematics.
		 */
		const physics::BoltKinematics& getKinematics(void) const;

	private:
		/// Non-owning pointer to the animated object, managed by the scene.
		graphics::SceneObject* object_;
		/// Independent scalar motion state for this bolt instance.
		physics::BoltKinematics kinematics_;
		/// Local position captured when the bolt is fully mounted.
		glm::vec3 mountedPosition_;
		/// Local orientation captured when the bolt is fully mounted.
		glm::quat mountedOrientation_;
	};
}

#endif // BRAKE_ASSEMBLY_BOLT_ANIMATION_HPP
