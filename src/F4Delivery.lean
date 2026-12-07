import F4Target

namespace F4Grounding

theorem retryDelivery : F4DeliveryTarget := by
  intro tape fuel
  induction fuel generalizing tape with
  | zero => simp [firstDelivery]
  | succ fuel ih =>
    cases tape with
    | nil => simp [firstDelivery]
    | cons ready rest =>
      cases ready with
      | true => simp [firstDelivery]
      | false =>
        obtain ⟨bounded, delivered⟩ := ih rest
        constructor
        · intro n hn
          obtain ⟨k, hk, rfl⟩ := Option.map_eq_some_iff.mp hn
          obtain ⟨_, upper⟩ := bounded k hk
          omega
        · intro h
          have ht : true ∈ rest.take fuel := by simpa using h
          obtain ⟨k, hk⟩ := delivered ht
          exact ⟨k + 1, by simp [firstDelivery, hk]⟩

end F4Grounding
