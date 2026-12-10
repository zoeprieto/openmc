#ifndef OPENMC_TALLIES_FILTER_ADJOINTSOURCEMESH_H
#define OPENMC_TALLIES_FILTER_ADJOINTSOURCEMESH_H

#include <cstdint>

#include "openmc/position.h"
#include "openmc/tallies/filter_mesh.h"

namespace openmc {

//==============================================================================
//! Indexes the birth location of neutron contributons to a mesh. Only
//! contributons created at or after the collision number given by
//! start_collision_ of the parent neutron are scored.
//==============================================================================

class AdjointSourceMeshFilter : public MeshFilter {
public:
  //----------------------------------------------------------------------------
  // Constructors, destructors

  ~AdjointSourceMeshFilter() = default;

  //----------------------------------------------------------------------------
  // Methods

  std::string type_str() const override { return "adjointsourcemesh"; }
  FilterType type() const override { return FilterType::ADJOINTSOURCEMESH; }

  void from_xml(pugi::xml_node node) override;

  void get_all_bins(const Particle& p, TallyEstimator estimator,
    FilterMatch& match) const override;

  void to_statepoint(hid_t filter_group) const override;

  //----------------------------------------------------------------------------
  // Accessors

  int start_collision() const { return start_collision_; }

  void set_start_collision(int start_collision);

protected:
  //----------------------------------------------------------------------------
  // Data members

  //! First collision number of the parent neutron whose contributons are scored
  int start_collision_ {1};
};

} // namespace openmc
#endif // OPENMC_TALLIES_FILTER_ADJOINTSOURCEMESH_H
