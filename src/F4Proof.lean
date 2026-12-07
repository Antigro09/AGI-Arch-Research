import F4Episode
import F4Witness

namespace F4Grounding

theorem f4FullModel : F4FullModelTarget :=
  ⟨candidateExact, minimaxAction, offerOptimal, replyCellSound, retryDelivery,
   stepCertified, episodeCertified, passiveLower, strictWitness, duplicateInvariant,
   stepResources, violationBound⟩

end F4Grounding
